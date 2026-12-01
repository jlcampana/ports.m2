// Dead or Alive (Tecmo, 1996; Rev. C, 10-ene-1997; MAME "doa", Model 2B CRX con la protección
// 317-0229): las ROMs, como ROM_START( doa ) de MAME (sega/model2.cpp), y lo que el motor (ports.m2)
// necesita saber del juego.
#include "game/game.h"

// (src/extras.cpp, solo en el juego y m2run; débiles para las herramientas que no lo enlazan)
namespace doa {
extern const game::option OPTIONS[] __attribute__((weak));
extern const int N_OPTIONS_EXT __attribute__((weak));
void frame(model2a &m, const int *v) __attribute__((weak));
bool wide_2d(model2a &m) __attribute__((weak));
}

namespace {
using namespace game;
const rom PROGRAM_C[] = {
	{ "epr-19379c.15", 0x5cc62fbe, MAINCPU, 0x000000, WORD32 },
	{ "epr-19380c.16", 0x58cfeaa9, MAINCPU, 0x000002, WORD32 },
};
const program PROGRAMS[] = { { "Rev. C", PROGRAM_C, 2 } };
const rom ROMS[] = {
	{ "mpr-19318.11", 0xab431bfe, MAIN_DATA, 0x0000000, WORD32 },
	{ "mpr-19319.12", 0xc5cb694d, MAIN_DATA, 0x0000002, WORD32 },
	{ "mpr-19316.9",  0x2d2d1b1a, MAIN_DATA, 0x0800000, WORD32 },
	{ "mpr-19317.10", 0x96b17bcf, MAIN_DATA, 0x0800002, WORD32 },
	{ "mpr-19314.7",  0xa8d963fb, MAIN_DATA, 0x1000000, WORD32 },
	{ "mpr-19315.8",  0x90ae5682, MAIN_DATA, 0x1000002, WORD32 },
	{ "mpr-19312.5",  0x1dcedb10, MAIN_DATA, 0x1800000, WORD32 },
	{ "mpr-19313.6",  0x8c63055e, MAIN_DATA, 0x1800002, WORD32 },
	{ "mpr-19322.17", 0xd0e6ecf0, POLYGONS, 0x0000000, WORD32 },
	{ "mpr-19325.21", 0x7cbe432d, POLYGONS, 0x0000002, WORD32 },
	{ "mpr-19323.18", 0x453d3f4a, POLYGONS, 0x0800000, WORD32 },
	{ "mpr-19326.22", 0xb976da02, POLYGONS, 0x0800002, WORD32 },
	{ "mpr-19324.19", 0x0d6bf454, POLYGONS, 0x1000000, WORD32 },
	{ "mpr-19327.23", 0x6a75634c, POLYGONS, 0x1000002, WORD32 },
	{ "mpr-19321.27", 0x9c49e845, TEXTURES, 0x000000, WORD32 },
	{ "mpr-19320.25", 0x190c017f, TEXTURES, 0x000002, WORD32 },
	{ "epr-19328.31", 0x400bdbfb, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-19329.32", 0x8fd2708a, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-19330.33", 0x0c69787d, SAMPLES, 0x200000, WORDSWAP },
	{ "mpr-19331.34", 0xc18ea0b8, SAMPLES, 0x400000, WORDSWAP },
	{ "mpr-19332.35", 0x2877f96f, SAMPLES, 0x600000, WORDSWAP },
};
const rom_copy COPIES[] = { { MAIN_DATA, 0x1800000, 0x1c00000, 0x400000 } };

// Display > HUD at the edges (píxeles del arcade, medidos en un combate): las barras (y 24-38; la del 1 en x 6-201, la
// del 2 en x 294-489, sus marcos de 2 px), los paneles de encima y los nombres de debajo
const hud_zone HUD[] = {
	{ 6, 24, 202, 39, hud_move::stretch_left, 2, 2 },
	{ 294, 24, 490, 39, hud_move::stretch_right, 2, 2 },
	{ 0, 0, 190, 24, hud_move::stretch_left, 10, 10 },
	{ 306, 0, 496, 24, hud_move::stretch_right, 10, 10 },
	{ 0, 39, 120, 60, hud_move::left },
	{ 376, 39, 496, 60, hud_move::right },
};
info make()
{
	info g{};
	g.id = "doa"; g.title = "Dead or Alive"; g.exe = "deadoralive"; g.zip = "doa.zip";
	g.pref_name = "Dead or Alive Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x2000000, 0x800000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.erase_ff = (1u << TEXTURES) | (1u << POLYGONS);   // (polygons: ROMREGION_ERASEFF)
	g.programs = PROGRAMS; g.n_programs = 1;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.copies = COPIES; g.n_copies = 1;
	g.prot_0229 = true;
	// los ajustes del modo test van en la EEPROM ("S32A", con su suma) y el juego trabaja con una copia en RAM: el
	// ajuste de monedas en 0x54fce8, FREE PLAY = 15 (0x8ae8c, la página COIN MODE); partida gratis lo pone cada frame
	g.settings = arcade_settings::ram_coin; g.coin_ram = 0x54fce8; g.free_play_coin = 15;
	// INPUT_PORTS_START( doa ): Punch 0x01, Kick 0x02, Hold (Free) 0x04
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Hold";
	if (&doa::N_OPTIONS_EXT) { g.options = doa::OPTIONS; g.n_options = doa::N_OPTIONS_EXT; g.frame = doa::frame; }
	if (doa::wide_2d) g.wide_2d = doa::wide_2d;
	g.hud_zones = HUD; g.n_hud_zones = int(sizeof HUD / sizeof HUD[0]);
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
