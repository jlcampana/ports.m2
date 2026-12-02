// Dynamite Cop (SEGA AM1, 1998; en Japón Dynamite Deka 2; MAME "dynamcop"): un beat 'em up de uno o dos jugadores,
// con el cifrado 315-5881 (317-0236-COM). Las ROMs, como los ROM_START de MAME (sega/model2.cpp): la placa Model 2A
// (dynamcop, Export; dyndeka2, Japón) o la 2B (dynamcopb, dyndeka2b); el resto de ROMs es el mismo (con otros nombres en
// cada placa: van por CRC). La 2C (dynamcopc, USA) no: el motor no tiene esa placa.
#include "game/game.h"

// los mapas del recompilador de las otras versiones (src/maps.cpp; la 2A Export, src/map.cpp)
extern const char MAP_2A_JAPAN[], MAP_2B_EXPORT[], MAP_2B_JAPAN[];

namespace {
using namespace game;
#define TGP_TABLES { "opr-14742a.45", 0x90c6b117, COPRO_TABLES, 0x000000, WORD32 }, \
                   { "opr-14743a.46", 0xae7f446b, COPRO_TABLES, 0x000002, WORD32 }
const rom PROGRAM_2A_EXPORT[] = {
	{ "epr-20930.12", 0xb8fc8ff7, MAINCPU, 0x000000, WORD32 },
	{ "epr-20931.13", 0x89d13f88, MAINCPU, 0x000002, WORD32 },
	TGP_TABLES,
};
const rom PROGRAM_2A_JAPAN[] = {
	{ "epr-20922.12", 0x0a8b5604, MAINCPU, 0x000000, WORD32 },
	{ "epr-20923.13", 0x83be73d4, MAINCPU, 0x000002, WORD32 },
	TGP_TABLES,
};
const rom PROGRAM_2B_EXPORT[] = {
	{ "epr-20944.15", 0x29b142f2, MAINCPU, 0x000000, WORD32 },
	{ "epr-20945.16", 0xc495912e, MAINCPU, 0x000002, WORD32 },
};
const rom PROGRAM_2B_JAPAN[] = {
	{ "epr-20936.15", 0x23ef98f2, MAINCPU, 0x000000, WORD32 },
	{ "epr-20937.16", 0x25a14e00, MAINCPU, 0x000002, WORD32 },
};
const program PROGRAMS[] = {
	{ "2A Export (dynamcop)", PROGRAM_2A_EXPORT, 4, true },
	{ "2A Japan (dyndeka2)", PROGRAM_2A_JAPAN, 4, true, MAP_2A_JAPAN },
	{ "2B Export (dynamcopb)", PROGRAM_2B_EXPORT, 2, false, MAP_2B_EXPORT },
	{ "2B Japan (dyndeka2b)", PROGRAM_2B_JAPAN, 2, false, MAP_2B_JAPAN },
};
const rom ROMS[] = {
	{ "epr-20932.14", 0x618a68bf, MAINCPU, 0x100000, WORD32 },
	{ "epr-20933.15", 0x13abe49c, MAINCPU, 0x100002, WORD32 },
	{ "mpr-20797.10", 0x87bab1e4, MAIN_DATA, 0x0000000, WORD32 },
	{ "mpr-20798.11", 0x40dd752b, MAIN_DATA, 0x0000002, WORD32 },
	{ "mpr-20795.8",  0x0ef85e12, MAIN_DATA, 0x0800000, WORD32 },
	{ "mpr-20796.9",  0x870139cb, MAIN_DATA, 0x0800002, WORD32 },
	{ "mpr-20793.6",  0x42ea08f8, MAIN_DATA, 0x1000000, WORD32 },
	{ "mpr-20794.7",  0x8e5cd1db, MAIN_DATA, 0x1000002, WORD32 },
	{ "mpr-20791.4",  0x4883d0df, MAIN_DATA, 0x1800000, WORD32 },
	{ "mpr-20792.5",  0x47becfa2, MAIN_DATA, 0x1800002, WORD32 },
	{ "mpr-20799.16", 0x424571bf, POLYGONS, 0x0000000, WORD32 },
	{ "mpr-20803.20", 0x61a8ad52, POLYGONS, 0x0000002, WORD32 },
	{ "mpr-20800.17", 0x3c2ee808, POLYGONS, 0x0800000, WORD32 },
	{ "mpr-20804.21", 0x03b35cb8, POLYGONS, 0x0800002, WORD32 },
	{ "mpr-20801.18", 0xc6914173, POLYGONS, 0x1000000, WORD32 },
	{ "mpr-20805.22", 0xf6605ede, POLYGONS, 0x1000002, WORD32 },
	{ "mpr-20802.19", 0xd11b5267, POLYGONS, 0x1800000, WORD32 },
	{ "mpr-20806.23", 0x0c942073, POLYGONS, 0x1800002, WORD32 },
	{ "mpr-20809.25", 0x3b7b4622, TEXTURES, 0x0000000, WORD32 },
	{ "mpr-20807.24", 0x1241e0f2, TEXTURES, 0x0000002, WORD32 },
	{ "mpr-20810.27", 0x838a10a7, TEXTURES, 0x0800000, WORD32 },
	{ "mpr-20808.26", 0x706bd495, TEXTURES, 0x0800002, WORD32 },
	{ "epr-20811.30", 0xa154b83e, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-20812.31", 0x695b6088, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-20813.32", 0x1908679c, SAMPLES, 0x200000, WORDSWAP },
	{ "mpr-20814.36", 0xe8ebc74c, SAMPLES, 0x400000, WORDSWAP },
	{ "mpr-20815.37", 0x1b5aaae4, SAMPLES, 0x600000, WORDSWAP },
};
const char *const ALT_ZIPS[] = { "dyndeka2.zip", "dynamcopb.zip", "dyndeka2b.zip" };
info make()
{
	info g{};
	g.id = "dynamcop"; g.title = "Dynamite Cop"; g.exe = "dynamitecop"; g.zip = "dynamcop.zip";
	g.pref_name = "Dynamite Cop Recomp";
	// (main_data: 0x2400000 en la 2A de MAME, pero solo se ven 0x2000000)
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x2000000, 0x1000000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.erase_ff = 0;   // (ninguna con ROMREGION_ERASEFF)
	g.alt_zips = ALT_ZIPS; g.n_alt_zips = 3;
	g.programs = PROGRAMS; g.n_programs = int(sizeof PROGRAMS / sizeof PROGRAMS[0]);
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.prot_5881 = 0x2c2a4a93;
	// los ajustes del modo test en la EEPROM: "S32A", el bloque de 0x08 a 0x2f (repetido en 0x30) con su suma en 0x08, un
	// CRC-16 de 0x0a-0x2f (0x4c280 en el programa Export); COIN/CREDIT SETTING en 0x10, desde 0 (#27 FREEPLAY = 26), y
	// 0x11 a 1 con FREEPLAY. Encontrados poniéndolo en COIN ASSIGNMENTS, saliendo y comparando la EEPROM. El juego la
	// lee al arrancar (a una copia en RAM, 0x513c00; el ajuste con el que juega, en 0x54d710)
	g.settings = arcade_settings::eeprom_block; g.free_play_coin = 26;
	g.eeprom = { "S32A", 0, 0x08, 0x0a, 38, 0x30, 0x10 };
	g.eeprom.copy_from = 0x08; g.eeprom.coin_add = 0; g.eeprom.free_at = 0x11; g.eeprom.crc16 = true;
	// INPUT_PORTS_START( dynamcop ): Punch 0x01, Kick 0x02, Jump 0x04
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Jump";
	g.guard_name = "Jump"; g.guard_plain = true;   // (la página de controles: "Jump", "Jump + Punch"...)
	// pantalla ancha: los fondos 2D (la selección de personaje y de misión) no siguen a los lados (su mapa repetido
	// daba retratos cortados en los bordes); los combates son 3D y se ensanchan igual
	g.wide_2d = [](model2a &) { return false; };
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
