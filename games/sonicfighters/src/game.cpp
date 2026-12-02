// Sonic the Fighters (Japón, MAME "sfight", Model 2B CRX): las ROMs, como ROM_START( sfight ) de
// MAME (sega/model2.cpp), y lo que el motor (ports.m2) necesita saber del juego.
#include "game/game.h"

// (src/extras.cpp, solo en el juego y m2run; débiles para las herramientas que no lo enlazan)
namespace sfight {
extern const game::option OPTIONS[] __attribute__((weak));
extern const int N_OPTIONS_EXT __attribute__((weak));
void frame(model2a &m, const int *v) __attribute__((weak));
bool in_fight(model2a &m) __attribute__((weak));
}

namespace {
using namespace game;
const rom PROGRAM[] = {
	{ "epr-19001.15", 0x9b088511, MAINCPU, 0x000000, WORD32 },
	{ "epr-19002.16", 0x46f510da, MAINCPU, 0x000002, WORD32 },
};
const program PROGRAMS[] = { { "Japan", PROGRAM, 2 } };
const rom ROMS[] = {
	{ "mpr-19007.11", 0x8b8ff751, MAIN_DATA, 0x0000000, WORD32 },
	{ "mpr-19008.12", 0xa94654f5, MAIN_DATA, 0x0000002, WORD32 },
	{ "mpr-19005.9",  0x98cd1127, MAIN_DATA, 0x0800000, WORD32 },
	{ "mpr-19006.10", 0xe79f0a26, MAIN_DATA, 0x0800002, WORD32 },
	{ "epr-19003.7",  0x63bae5c5, MAIN_DATA, 0x1000000, WORD32 },
	{ "epr-19004.8",  0xc10c9f39, MAIN_DATA, 0x1000002, WORD32 },
	{ "mpr-19015.29", 0xc74d99e3, COPRO_DATA, 0x000000, WORD32 },
	{ "mpr-19016.30", 0x746ae931, COPRO_DATA, 0x000002, WORD32 },
	{ "mpr-19009.17", 0xfd410350, POLYGONS, 0x000000, WORD32 },
	{ "mpr-19012.21", 0x9bb7b5b6, POLYGONS, 0x000002, WORD32 },
	{ "mpr-19010.18", 0x6fd94187, POLYGONS, 0x800000, WORD32 },
	{ "mpr-19013.22", 0x9e232fe5, POLYGONS, 0x800002, WORD32 },
	{ "mpr-19019.27", 0x59121896, TEXTURES, 0x000000, WORD32 },
	{ "mpr-19017.25", 0x7b298379, TEXTURES, 0x000002, WORD32 },
	{ "mpr-19020.28", 0x9540dba0, TEXTURES, 0x800000, WORD32 },
	{ "mpr-19018.26", 0x3b7e7a12, TEXTURES, 0x800002, WORD32 },
	{ "epr-19021.31", 0x0b9f7583, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-19022.32", 0x4381869b, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-19023.33", 0x07c67f88, SAMPLES, 0x200000, WORDSWAP },
	{ "mpr-19024.34", 0x15ff76d3, SAMPLES, 0x400000, WORDSWAP },
	{ "mpr-19025.35", 0x6ad8fb70, SAMPLES, 0x600000, WORDSWAP },
};
// ROM_COPY( "main_data", 0x1000000, 0x1100000..0x1f00000, 0x100000 ): el epr-19003/19004 repetido
constexpr rom_copy C(uint32_t to) { return { MAIN_DATA, 0x1000000, to, 0x100000 }; }
const rom_copy COPIES[] = { C(0x1100000), C(0x1200000), C(0x1300000), C(0x1400000), C(0x1500000), C(0x1600000),
	C(0x1700000), C(0x1800000), C(0x1900000), C(0x1a00000), C(0x1b00000), C(0x1c00000), C(0x1d00000), C(0x1e00000),
	C(0x1f00000) };

// v0.1.0 escribía en GAME ASSIGNMENT los ajustes de VF2 en sus posiciones: el bit 6 de 0x3351 (el
// tiempo del asalto de Sonic: sin tiempo, los asaltos acaban enseguida) y 3 asaltos en versus en
// 0x3341. Si se ve ese bit, los dos vuelven a los de fábrica (2 y 2) y se firma el bloque de nuevo
// (CRC-16 CCITT de 0x3340-0x335f en 0x3302).
bool fix_backup(uint8_t *b, size_t n)
{
	constexpr size_t S = 0x3300;
	if (n < S + 0x60 || !(b[S + 0x51] & 0x40) || b[S + 0x51] > 0x4f) return false;
	b[S + 0x51] = 2;
	if (b[S + 0x41] == 3) b[S + 0x41] = 2;
	uint16_t crc = 0;
	for (size_t i = S + 0x40; i < S + 0x60; i++) {
		crc ^= uint16_t(b[i] << 8);
		for (int k = 0; k < 8; k++) crc = (crc & 0x8000) ? uint16_t((crc << 1) ^ 0x1021) : uint16_t(crc << 1);
	}
	b[S + 2] = uint8_t(crc); b[S + 3] = uint8_t(crc >> 8);
	return true;
}

// Display > HUD at the edges (píxeles del arcade, medidos en un combate): las barras (su marco en x 24-209 y 30-63, la
// del 2 en espejo; segmentos y greca de 8 px: period 8), los aros dorados de sus extremos y los nombres
const hud_zone HUD[] = {
	{ 24, 30, 210, 64, hud_move::stretch_left, 8, 6, 8 },
	{ 286, 30, 472, 64, hud_move::stretch_right, 8, 6, 8 },
	{ 0, 18, 32, 90, hud_move::left },
	{ 464, 18, 496, 90, hud_move::right },
	{ 32, 64, 140, 86, hud_move::left },
	{ 356, 64, 464, 86, hud_move::right },
};
info make()
{
	info g{};
	g.id = "sfight"; g.title = "Sonic the Fighters"; g.exe = "sonicfighters"; g.zip = "sfight.zip";
	g.pref_name = "Sonic the Fighters Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x1000000, 0x1000000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.programs = PROGRAMS; g.n_programs = 1;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.copies = COPIES; g.n_copies = int(sizeof COPIES / sizeof COPIES[0]);
	// INPUT_PORTS_START( schamp ): Punch 0x01, Kick 0x02, Barrier 0x04
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Barrier";
	g.guard_name = "Barrier";   // (la pantalla de controles: "Barrier (Guard)")
	// los ajustes del modo test, como VF2 (AM2): RAM con batería en 0x3300 (copia en 0x59c300); FREE PLAY
	// es el 26 en 0x24 (0x1b70: cmpobne 26), con el bit 1 de 0x20 a cero
	g.fix_backup = fix_backup;
	g.settings = arcade_settings::backup_vf2; g.free_play_coin = 26; g.assign_end = 0x60;
	// Extras: los jefes del arcade jugables (src/extras.cpp)
	if (&sfight::N_OPTIONS_EXT) { g.options = sfight::OPTIONS; g.n_options = sfight::N_OPTIONS_EXT; g.frame = sfight::frame; }
	g.extras_help = "The arcade's hidden characters: Metal Sonic, Dr. Eggman and his robot, playable.";
	g.training_room = true;   // (Display > Stage)
	if (sfight::in_fight) g.in_fight = sfight::in_fight;
	g.hud_zones = HUD; g.n_hud_zones = int(sizeof HUD / sizeof HUD[0]);
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
