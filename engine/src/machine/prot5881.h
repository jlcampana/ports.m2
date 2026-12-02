// license:BSD-3-Clause
// copyright-holders:David Haywood, Andreas Naive, Olivier Galibert, Samuel Neves
// (ports.m2: MAME's sega_315_5881_crypt_device without the device framework, and the memory map the Model 2
// games with it have: model2_state::model2_5881_mem, iomap_le, crypt_read_callback)
//
// Sega 315-5881: a stream cipher (two 4-round Feistel networks in counter mode over 16-bit words) followed by
// an optional line decompression. The game writes the encrypted data to the chip's RAM and reads it back
// decrypted. Dynamite Cop uses it (key 317-0236-COM).
//   0x01d80000-0x01d8ffff  RAM: the encrypted words, read by the chip (16-bit words, byte-swapped)
//   0x01d90000             read (low half): ready (0: never busy)
//   0x01d90008             write: the source address in words (low half), its high half (high half, always 0)
//   0x01d9000c             write (low half): the sub-key; read (high half): the next decrypted word
#pragma once
#include <cstdint>
#include <memory>
#include <vector>

class prot5881
{
public:
	prot5881() { reset(); }
	void set_key(uint32_t k) { key = k; }
	void reset();
	bool covers(uint32_t a) const { return a >= 0x01d80000 && a < 0x01da0000; }
	uint32_t read(uint32_t a, uint32_t mem_mask);            // (a: the dword's address)
	void write(uint32_t a, uint32_t v, uint32_t mem_mask);
	// (los estados: todo lo que cambia; sane, lo que se usa de índice dentro de lo que hace el chip)
	template <class IO> void state(IO &io)
	{
		io.vec(m_ram);
		io.pod(buffer); io.pod(line_a); io.pod(line_b);
		bool prev_is_a = line_buffer_prev == line_a;
		io.pod(prev_is_a);
		line_buffer = prev_is_a ? line_b : line_a; line_buffer_prev = prev_is_a ? line_a : line_b;
		io.pod(first_read); io.pod(prot_cur_address); io.pod(subkey); io.pod(dec_hist); io.pod(dec_header); io.pod(enc_ready);
		io.pod(buffer_pos); io.pod(line_buffer_pos); io.pod(line_buffer_size); io.pod(buffer_bit); io.pod(buffer_bit2);
		io.pod(buffer2); io.pod(buffer2a); io.pod(block_size); io.pod(block_pos); io.pod(block_numlines); io.pod(done_compression);
	}
	bool sane() const
	{
		return m_ram.size() == 0x10000 && buffer_pos >= 0 && (buffer_pos <= BUFFER_SIZE || (dec_header & FLAG_COMPRESSED)) && line_buffer_size >= 0 &&
		       line_buffer_size <= LINE_SIZE && line_buffer_pos >= 0 && line_buffer_pos <= line_buffer_size && buffer_bit >= -1 &&
		       buffer_bit <= 7 && buffer_bit2 >= 0 && buffer_bit2 <= 15;
	}

private:
	std::vector<uint8_t> m_ram = std::vector<uint8_t>(0x10000, 0);

	bool first_read = false;

	enum {
		BUFFER_SIZE = 2, LINE_SIZE = 512,
		FLAG_COMPRESSED = 0x20000
	};

	uint32_t key = 0;

	uint8_t buffer[BUFFER_SIZE];
	uint8_t line_a[LINE_SIZE], line_b[LINE_SIZE];
	uint8_t *line_buffer = line_a, *line_buffer_prev = line_b;
	uint32_t prot_cur_address = 0;
	uint16_t subkey = 0, dec_hist = 0;
	uint32_t dec_header = 0;

	bool enc_ready = false;

	int buffer_pos = 0, line_buffer_pos = 0, line_buffer_size = 0, buffer_bit = 0, buffer_bit2 = 0;
	uint8_t buffer2[2]{};
	uint16_t buffer2a = 0;

	int block_size = 0;
	int block_pos = 0;
	int block_numlines = 0;
	int done_compression = 0;

	struct sbox {
		uint8_t table[64];
		int inputs[6];      // positions of the inputs bits, -1 means no input except from key
		int outputs[2];     // positions of the output bits
	};

	static const sbox fn1_sboxes[4][4];
	static const sbox fn2_sboxes[4][4];

	static const int FN1GK = 38;
	static const int FN2GK = 32;
	static const int fn1_game_key_scheduling[FN1GK][2];
	static const int fn2_game_key_scheduling[FN2GK][2];
	static const int fn1_sequence_key_scheduling[20][2];
	static const int fn2_sequence_key_scheduling[16];
	static const int fn2_middle_result_scheduling[16];

	static const uint8_t trees[9][2][32];

	uint16_t m_read(uint32_t addr) const;    // (crypt_read_callback)
	uint16_t ready_r() { return 0; }
	void addrlo_w(uint16_t data);
	void addrhi_w(uint16_t data);
	void subkey_le_w(uint16_t data) { set_subkey(data); }
	uint16_t decrypt_le_r();
	uint16_t decrypt_be_r();
	uint16_t do_decrypt(uint8_t *&base);
	void set_addr_low(uint16_t data);
	void set_addr_high(uint16_t data);
	void set_subkey(uint16_t data);

	int feistel_function(int input, const struct sbox *sboxes, uint32_t subkeys);
	uint16_t block_decrypt(uint32_t game_key, uint16_t sequence_key, uint16_t counter, uint16_t data);

	uint16_t get_decrypted_16();
	int get_compressed_bit();

	void enc_start();
	void enc_fill();
	void line_fill();
};
