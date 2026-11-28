// license:BSD-3-Clause
// copyright-holders:David Haywood, Samuel Neves, Peter Wilhelmsen, Morten Shearman Kirkegaard
// (ports.m2: from MAME's src/devices/machine/315-5838_317-0229_comp.cpp, variant 317-0229 only, and
// sega/model2.cpp's model2_0229_mem; see prot0229.h. The algorithm and its notes are MAME's.)
#include "prot0229.h"
#include <algorithm>
#include <cstring>
#include <iterator>

static inline unsigned bit(uint32_t v, unsigned b) { return (v >> b) & 1; }

void prot0229::reset()
{
	std::fill(std::begin(m_tree), std::end(m_tree), 0);
	std::fill(std::begin(m_dictionary), std::end(m_dictionary), 0);
	m_tree_words = 0;
	m_dictionary_bytes = 0;
	m_upload_dictionary = false;
	m_source = 0;
	m_word = 0;
	m_bits = 0;
	m_output = 0xffff;
	m_abort = false;
	m_dummy = true;
	m_status = false;
	std::fill(m_ram.begin(), m_ram.end(), 0);
}

// sega_0229_source_r: a 32 KB window of little-endian i960 RAM, in 16-bit words
uint16_t prot0229::source_word(uint32_t offset) const
{
	const uint32_t o = (offset & 0x3fff) * 2;
	return uint16_t(m_ram[o] | m_ram[o + 1] << 8);
}

uint16_t prot0229::decipher(uint16_t ciphertext) const
{
	// 317-0229's routing, substitution tables and affine masks
	static constexpr uint8_t ROUTING[4] = { 3, 2, 0, 1 };
	static constexpr uint8_t SBOXES[4][8] = { { 6, 0, 5, 4, 7, 2, 1, 3 }, { 5, 6, 1, 3, 7, 0, 4, 2 },
											  { 2, 6, 0, 1, 3, 4, 7, 5 }, { 6, 5, 7, 4, 1, 3, 0, 2 } };
	static constexpr uint8_t AFFINE[4] = { 0b10010, 0b10001, 0b00100, 0b11010 };
	static constexpr uint8_t OUTPUT_BITS[4][3] = { { 0, 1, 7 }, { 2, 5, 9 }, { 4, 10, 13 }, { 6, 11, 15 } };
	static constexpr uint8_t AFFINE_BITS[4] = { 3, 8, 12, 14 };

	auto x = [ciphertext](unsigned b) { return bit(ciphertext, b); };
	const uint8_t lanes[4] = {
		uint8_t((x(5) ^ x(12)) | ((x(7) ^ x(9)) << 1) | (x(14) << 2)),
		uint8_t(x(6) | (x(8) << 1) | (x(15) << 2)),
		uint8_t((x(1) ^ x(8)) | (x(7) << 1) | (x(12) << 2)),
		uint8_t(x(3) | (x(4) << 1) | (x(10) << 2))
	};
	const uint8_t affine = uint8_t(x(0) | ((x(0) ^ x(2)) << 1) | ((x(11) ^ x(14)) << 2) | ((x(4) ^ x(13)) << 3) | 16);
	uint16_t result = 0;
	for (unsigned group = 0; group < 4; ++group) {
		const uint8_t value = SBOXES[group][lanes[ROUTING[group]]];
		for (unsigned b = 0; b < 3; ++b) result |= uint16_t(bit(value, b) << OUTPUT_BITS[group][b]);
		uint8_t parity = affine & AFFINE[group];
		parity ^= parity >> 4;
		parity ^= parity >> 2;
		parity ^= parity >> 1;
		result |= uint16_t((parity & 1) << AFFINE_BITS[group]);
	}
	return result;
}

void prot0229::table_w(int offset, uint16_t data)
{
	if (!(offset & 1)) {
		m_upload_dictionary = bit(data, 7);
		if (m_upload_dictionary) m_dictionary_bytes = 0;
		else m_tree_words = 0;
	} else if (m_upload_dictionary) {
		if (m_dictionary_bytes < std::size(m_dictionary)) {
			m_dictionary[m_dictionary_bytes++] = uint8_t(data >> 8);
			m_dictionary[m_dictionary_bytes++] = uint8_t(data & 0xff);
		}
	} else if (m_tree_words < std::size(m_tree)) {
		m_tree[m_tree_words++] = data;
	}
}

uint8_t prot0229::decompress_byte()
{
	if (m_abort || m_tree_words != std::size(m_tree) || m_dictionary_bytes != std::size(m_dictionary)) return 0xff;
	uint16_t code = 0;
	for (unsigned length = 1; length <= 12; ++length) {
		if (!m_bits) {
			m_word = decipher(source_word(m_source));
			m_source = (m_source + 1) & 0x007fffff;
			m_bits = 16;
		}
		code = uint16_t((code << 1) | bit(m_word, --m_bits));
		for (unsigned entry = 0; entry < std::size(m_tree); entry += 2) {
			if (((m_tree[entry] >> 8) & 0xff) != length) continue;
			const uint16_t first = uint16_t(m_tree[entry + 1] >> (12 - length));
			uint16_t limit = uint16_t(1u << length);
			for (unsigned next = entry + 2; next < std::size(m_tree); next += 2)
				if (m_tree[next + 1] != m_tree[entry + 1]) { limit = uint16_t(m_tree[next + 1] >> (12 - length)); break; }
			if (code >= first && code < limit) {
				const unsigned index = (m_tree[entry] & 0xff) + code - first;
				if (index < std::size(m_dictionary)) return m_dictionary[index];
			}
		}
	}
	m_abort = true;   // (invalid tables or data: no endless loop, no read past the dictionary)
	return 0xff;
}

uint16_t prot0229::data_r()
{
	m_output = uint16_t(decompress_byte() << 8);
	m_output |= decompress_byte();
	return m_output;
}

// doa_prot_r: the first halfword after a source write is discarded (its hardware value unknown)
uint16_t prot0229::prot_r()
{
	if (m_dummy) { m_dummy = false; return 0; }
	return data_r();
}

uint32_t prot0229::read(uint32_t a, uint32_t mem_mask)
{
	if (a == 0x01d8400c) {   // doa_unk_r (a 32-bit handler: once per access)
		m_status = !m_status;
		return m_status ? 0xffff : 0xfff0;
	}
	if (a == 0x01d87ff8) {   // a 16-bit handler: once per half the access covers, the low half first
		uint32_t v = 0;
		if (mem_mask & 0x0000ffff) v |= prot_r();
		if (mem_mask & 0xffff0000) v |= uint32_t(prot_r()) << 16;
		return v;
	}
	uint32_t v;
	memcpy(&v, &m_ram[a & 0x7ffc], 4);
	return v;
}

void prot0229::write(uint32_t a, uint32_t v, uint32_t mem_mask)
{
	if (a == 0x01d87ff0) {   // doa_source_w: source_w (COMBINE_DATA), then the next read's first half is discarded
		m_source = ((m_source & ~mem_mask) | (v & mem_mask)) & 0x007fffff;
		m_word = 0;
		m_bits = 0;
		m_abort = false;
		m_dummy = true;
		return;
	}
	if (a == 0x01d87ff4) {   // table_w, a 16-bit handler: offset 0 the low half, 1 the high half
		if (mem_mask & 0x0000ffff) table_w(0, uint16_t(v));
		if (mem_mask & 0xffff0000) table_w(1, uint16_t(v >> 16));
		return;
	}
	uint32_t w;
	memcpy(&w, &m_ram[a & 0x7ffc], 4);
	w = (w & ~mem_mask) | (v & mem_mask);
	memcpy(&m_ram[a & 0x7ffc], &w, 4);
}
