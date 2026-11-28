#include "romset.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <zlib.h>

namespace romset {

namespace {

// ---- a minimal zip reader: the central directory, stored and deflated entries ----

struct entry { std::string name; uint32_t crc = 0, csize = 0, usize = 0, local = 0; uint16_t method = 0; };

uint16_t le16(const uint8_t *p) { return uint16_t(p[0] | p[1] << 8); }
uint32_t le32(const uint8_t *p) { return uint32_t(p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24); }

struct zip
{
	std::vector<uint8_t> data;
	std::vector<entry> entries;

	bool open(const std::string &path)
	{
		// vf2.zip is about 20 MB: anything over 256 MB isn't the set, and isn't read
		std::error_code ec;
		const uintmax_t size = std::filesystem::file_size(path, ec);
		if (ec || size < 22 || size > (256u << 20)) return false;
		FILE *f = fopen(path.c_str(), "rb");
		if (!f) return false;
		const long n = long(size);
		data.resize(size_t(n));
		const bool got = fread(data.data(), 1, data.size(), f) == data.size();
		fclose(f);
		if (!got) return false;
		// the end of central directory record, within the last 64 KB
		long eocd = -1;
		for (long i = n - 22; i >= 0 && i >= n - 22 - 65535; i--)
			if (le32(&data[i]) == 0x06054b50) { eocd = i; break; }
		if (eocd < 0) return false;
		const uint16_t count = le16(&data[eocd + 10]);
		size_t at = le32(&data[eocd + 16]);
		for (int k = 0; k < count; k++) {
			if (at + 46 > data.size() || le32(&data[at]) != 0x02014b50) return false;
			entry e;
			e.method = le16(&data[at + 10]);
			e.crc = le32(&data[at + 16]);
			e.csize = le32(&data[at + 20]);
			e.usize = le32(&data[at + 24]);
			const uint16_t nlen = le16(&data[at + 28]), xlen = le16(&data[at + 30]), clen = le16(&data[at + 32]);
			e.local = le32(&data[at + 42]);
			if (at + 46 + nlen > data.size()) return false;
			e.name.assign(reinterpret_cast<const char *>(&data[at + 46]), nlen);
			const size_t slash = e.name.find_last_of('/');
			if (slash != std::string::npos) e.name = e.name.substr(slash + 1);
			entries.push_back(e);
			at += 46 + nlen + xlen + clen;
		}
		return true;
	}

	bool read(const entry &e, std::vector<uint8_t> &out) const
	{
		const size_t local = e.local;
		if (local + 30 > data.size() || le32(&data[local]) != 0x04034b50) return false;
		const size_t start = local + 30 + le16(&data[local + 26]) + le16(&data[local + 28]);
		if (start + size_t(e.csize) > data.size() || e.usize > (64u << 20)) return false;
		out.resize(e.usize);
		if (e.method == 0) {
			if (e.csize != e.usize) return false;
			memcpy(out.data(), &data[start], e.usize);
		} else if (e.method == 8) {
			z_stream z{};
			if (inflateInit2(&z, -MAX_WBITS) != Z_OK) return false;
			z.next_in = const_cast<Bytef *>(&data[start]);
			z.avail_in = e.csize;
			z.next_out = out.data();
			z.avail_out = e.usize;
			const int r = inflate(&z, Z_FINISH);
			inflateEnd(&z);
			if (r != Z_STREAM_END || z.total_out != e.usize) return false;
		} else {
			return false;
		}
		return uint32_t(crc32(0, out.data(), uInt(out.size()))) == e.crc;
	}
};

using game::rom;

void place(std::vector<uint8_t> &r, const rom &ro, const std::vector<uint8_t> &d)
{
	const size_t off = ro.offset;
	switch (ro.kind) {
	case game::WORD32:
		for (size_t i = 0; i + 1 < d.size() && off + 2 * i + 1 < r.size(); i += 2) { r[off + 2 * i] = d[i]; r[off + 2 * i + 1] = d[i + 1]; }
		break;
	case game::WORDSWAP:
		for (size_t i = 0; i + 1 < d.size() && off + i + 1 < r.size(); i += 2) { r[off + i] = d[i + 1]; r[off + i + 1] = d[i]; }
		break;
	case game::BYTE32:
		for (size_t i = 0; i < d.size() && off + 4 * i < r.size(); i++) r[off + 4 * i] = d[i];
		break;
	}
}

} // namespace

const char *region_name(int r)
{
	static const char *const NAMES[N_REGIONS] = { "maincpu", "main_data", "copro_data", "polygons", "textures",
		"audiocpu", "samples", "copro_tgp_tables", "other_data", "video_unk" };
	return r >= 0 && r < N_REGIONS ? NAMES[r] : "?";
}

result load(const std::string &path)
{
	const game::info &g = game::get();
	result res;
	zip z;
	if (!z.open(path)) { res.error = "Cannot read " + path + " as a zip file."; return res; }
	for (int r = 0; r < N_REGIONS; r++) res.regions[r].assign(g.region_size[r], (g.erase_ff >> r & 1) ? 0xff : 0);
	int bad = 0;
	std::vector<uint8_t> d;
	// Por CRC primero (con cualquier nombre); si no está, se informa de un archivo del mismo nombre con otro contenido
	auto find = [&](const rom &ro, rom_status &st) -> const entry * {
		const entry *e = nullptr;
		for (const entry &x : z.entries) if (x.crc == ro.crc && x.name == ro.name) { e = &x; break; }
		if (!e) for (const entry &x : z.entries) if (x.crc == ro.crc) { e = &x; break; }
		if (!e) {
			st.state = rom_status::MISSING;
			for (const entry &x : z.entries) if (x.name == ro.name) st.state = rom_status::WRONG;
		}
		return e;
	};
	auto load_rom = [&](const rom &ro) {
		rom_status st{ ro.name, ro.crc, ro.region, ro.offset, rom_status::OK };
		const entry *e = find(ro, st);
		if (e && !z.read(*e, d)) st.state = rom_status::DAMAGED;
		else if (e) place(res.regions[ro.region], ro, d);
		if (st.state != rom_status::OK) {
			if (!bad++) res.error = std::string("Not a complete ") + g.title + " set (MAME's \"" + g.id + "\"). Missing or wrong:";
			res.error += std::string(" ") + ro.name;
		}
		res.roms.push_back(st);
	};
	// El programa: la primera versión que esté entera en el zip (la 0 si no hay ninguna)
	int version = 0;
	for (int v = 0; v < g.n_programs; v++) {
		bool all = true;
		for (int i = 0; i < g.programs[v].n_roms; i++) { rom_status st{}; if (!find(g.programs[v].roms[i], st)) all = false; }
		if (all) { version = v; break; }
	}
	res.version = g.programs[version].label;
	for (int i = 0; i < g.programs[version].n_roms; i++) load_rom(g.programs[version].roms[i]);
	for (int i = 0; i < g.n_roms; i++) load_rom(g.roms[i]);
	for (int i = 0; i < g.n_copies; i++) {
		const game::rom_copy &c = g.copies[i];
		auto &r = res.regions[c.region];
		if (size_t(c.from) + c.size <= r.size() && size_t(c.to) + c.size <= r.size()) memmove(&r[c.to], &r[c.from], c.size);
	}
	res.ok = bad == 0;
	return res;
}

} // namespace romset
