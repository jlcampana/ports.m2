// Fighting Vipers (Rev. D, MAME "fvipers", Model 2B CRX): las ROMs, como ROM_START( fvipers ) de
// MAME (sega/model2.cpp), y lo que el motor (ports.m2) necesita saber del juego.
#include "game/game.h"

// (src/extras.cpp, solo en el juego y m2run; débiles para las herramientas que no lo enlazan)
namespace fvipers {
extern const game::option OPTIONS[] __attribute__((weak));
extern const int N_OPTIONS_EXT __attribute__((weak));
void frame(model2a &m, const int *v) __attribute__((weak));
bool wide_2d(model2a &m) __attribute__((weak));
bool in_fight(model2a &m) __attribute__((weak));
}

namespace {
using namespace game;
// Rev. D: el programa y los datos epr-18604d..18611d
const rom PROGRAM_D[] = {
	{ "epr-18606d.15", 0x7334de7d, MAINCPU, 0x000000, WORD32 },
	{ "epr-18607d.16", 0x700d2ade, MAINCPU, 0x000002, WORD32 },
	{ "epr-18604d.13", 0x704fdfcf, MAINCPU, 0x040000, WORD32 },
	{ "epr-18605d.14", 0x7dddf81f, MAINCPU, 0x040002, WORD32 },
	{ "epr-18610d.7",  0xa1871703, MAIN_DATA, 0x1000000, WORD32 },
	{ "epr-18611d.8",  0x39a75fee, MAIN_DATA, 0x1000002, WORD32 },
	{ "epr-18608d.5",  0x5bc11881, MAIN_DATA, 0x1800000, WORD32 },
	{ "epr-18609d.6",  0xcd426035, MAIN_DATA, 0x1800002, WORD32 },
};
const program PROGRAMS[] = { { "Rev. D", PROGRAM_D, 8 } };
const rom ROMS[] = {
	{ "mpr-18614.11", 0x0ebc899f, MAIN_DATA, 0x0000000, WORD32 },
	{ "mpr-18615.12", 0x018abdb7, MAIN_DATA, 0x0000002, WORD32 },
	{ "mpr-18612.9",  0x1f174cd1, MAIN_DATA, 0x0800000, WORD32 },
	{ "mpr-18613.10", 0xf057cdf2, MAIN_DATA, 0x0800002, WORD32 },
	{ "mpr-18622.29", 0xc74d99e3, COPRO_DATA, 0x000000, WORD32 },
	{ "mpr-18623.30", 0x746ae931, COPRO_DATA, 0x000002, WORD32 },
	{ "mpr-18616.17", 0x15a239be, POLYGONS, 0x000000, WORD32 },
	{ "mpr-18619.21", 0x9d5e8e2b, POLYGONS, 0x000002, WORD32 },
	{ "mpr-18617.18", 0xa62cab7d, POLYGONS, 0x400000, WORD32 },
	{ "mpr-18620.22", 0x4d432afd, POLYGONS, 0x400002, WORD32 },
	{ "mpr-18618.19", 0xadab589f, POLYGONS, 0x800000, WORD32 },
	{ "mpr-18621.23", 0xf5eeaa95, POLYGONS, 0x800002, WORD32 },
	{ "mpr-18626.27", 0x9df0a961, TEXTURES, 0x000000, WORD32 },
	{ "mpr-18624.25", 0x1d74433e, TEXTURES, 0x000002, WORD32 },
	{ "mpr-18627.28", 0x946175a0, TEXTURES, 0x800000, WORD32 },
	{ "mpr-18625.26", 0x182fd572, TEXTURES, 0x800002, WORD32 },
	{ "epr-18628.31", 0xaa7dd79f, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-18629.32", 0x5d0006cc, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-18630.33", 0x9d405615, SAMPLES, 0x200000, WORDSWAP },
	{ "mpr-18631.34", 0x9dae5b45, SAMPLES, 0x400000, WORDSWAP },
	{ "mpr-18632.35", 0x39da6805, SAMPLES, 0x600000, WORDSWAP },
};
// ROM_COPY: epr-18610d/18611d repetidos en 0x1100000-0x1700000; epr-18608d/18609d en 0x1900000-0x1f00000
constexpr rom_copy A(uint32_t to) { return { MAIN_DATA, 0x1000000, to, 0x100000 }; }
constexpr rom_copy B(uint32_t to) { return { MAIN_DATA, 0x1800000, to, 0x100000 }; }
const rom_copy COPIES[] = { A(0x1100000), A(0x1200000), A(0x1300000), A(0x1400000), A(0x1500000), A(0x1600000), A(0x1700000),
	B(0x1900000), B(0x1a00000), B(0x1b00000), B(0x1c00000), B(0x1d00000), B(0x1e00000), B(0x1f00000) };

// Display > HUD at the edges (píxeles del arcade, medidos en un combate): las barras (y 31-52; la del 1 en x 31-220, su
// marco exterior 8 px y el interior 4; la del 2 en x 275-464), las figuras de armadura de los lados y los nombres
const hud_zone HUD[] = {
	{ 31, 31, 221, 53, hud_move::stretch_left, 8, 4 },
	{ 275, 31, 465, 53, hud_move::stretch_right, 8, 4 },
	{ 0, 0, 31, 110, hud_move::left },
	{ 465, 0, 496, 110, hud_move::right },
	{ 31, 53, 140, 76, hud_move::left },
	{ 356, 53, 465, 76, hud_move::right },
};
info make()
{
	info g{};
	g.id = "fvipers"; g.title = "Fighting Vipers"; g.exe = "fightingvipers"; g.zip = "fvipers.zip";
	g.pref_name = "Fighting Vipers Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x1000000, 0x1000000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.programs = PROGRAMS; g.n_programs = 1;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.copies = COPIES; g.n_copies = int(sizeof COPIES / sizeof COPIES[0]);
	// INPUT_PORTS( vf2 ): Punch 0x01, Kick 0x02, Guard 0x04
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Guard";
	// los ajustes del modo test, como VF2 (AM2; hasta lleva su nombre): RAM con batería en 0x3300;
	// FREE PLAY es el 26 en 0x24 (0x27bc: cmpobne 26); GAME ASSIGNMENT 0x3340-0x335c
	g.settings = arcade_settings::backup_vf2; g.free_play_coin = 26; g.assign_end = 0x5d;
	if (&fvipers::N_OPTIONS_EXT) { g.options = fvipers::OPTIONS; g.n_options = fvipers::N_OPTIONS_EXT; g.frame = fvipers::frame; }
	if (fvipers::wide_2d) g.wide_2d = fvipers::wide_2d;   // (pantalla ancha: el fondo de tiles a los lados solo en combate)
	g.training_room = true;   // (Display > Stage)
	if (fvipers::in_fight) g.in_fight = fvipers::in_fight;
	g.hud_zones = HUD; g.n_hud_zones = int(sizeof HUD / sizeof HUD[0]);
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
