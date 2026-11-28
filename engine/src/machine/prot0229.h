// license:BSD-3-Clause
// copyright-holders:David Haywood, Samuel Neves, Peter Wilhelmsen, Morten Shearman Kirkegaard
// (ports.m2: MAME's sega_315_5838_comp_device, variant 317-0229, without the device framework, and the
// memory map Dead or Alive has on Model 2B: model2_state::model2_0229_mem, doa_prot_r, doa_source_w,
// doa_unk_r, sega_0229_source_r)
//
// Sega 317-0229: a fixed word substitution followed by a programmable prefix decompression. Dead or
// Alive checks a 48-character string it gets from it at start-up.
//   0x01d80000-0x01d87fff  RAM: the source words, read by the chip (32 KB, 16-bit little-endian words)
//   0x01d87ff0             write: the source address (in words) - the RAM there isn't written
//   0x01d87ff4             write, 16 bits a half: the mode (low half) then a tree/dictionary word (high half)
//   0x01d87ff8             read, 16 bits a half: two decoded bytes (the first half after a source write is 0)
//   0x01d8400c             read: a status that toggles 0xffff / 0xfff0 on each read
#pragma once
#include <cstdint>
#include <vector>

class prot0229
{
public:
	prot0229() { reset(); }
	void reset();
	bool covers(uint32_t a) const { return a >= 0x01d80000 && a < 0x01d88000; }
	uint32_t read(uint32_t a, uint32_t mem_mask);            // (a: the dword's address)
	void write(uint32_t a, uint32_t v, uint32_t mem_mask);

private:
	std::vector<uint8_t> m_ram = std::vector<uint8_t>(0x8000, 0);
	uint16_t m_tree[24];
	uint8_t m_dictionary[256];
	uint8_t m_tree_words;
	uint16_t m_dictionary_bytes;
	bool m_upload_dictionary;
	uint32_t m_source;
	uint16_t m_word;
	uint8_t m_bits;
	uint16_t m_output;
	bool m_abort;
	bool m_dummy = true;    // (doa_prot_r: the first halfword after a source write is discarded)
	bool m_status = false;  // (doa_unk_r)

	uint16_t source_word(uint32_t offset) const;
	uint16_t decipher(uint16_t ciphertext) const;
	uint8_t decompress_byte();
	uint16_t data_r();
	uint16_t prot_r();
	void table_w(int offset, uint16_t data);
};
