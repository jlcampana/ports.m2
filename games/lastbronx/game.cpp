// Last Bronx (Export rev. A, MAME "lastbrnx", Model 2B CRX): el juego de ejemplo del motor, el
// primero que se portó (~/Projects/ports.lastbronx). ROM_START( lastbrnx ) de MAME.
#include "game/game.h"

namespace {
using namespace game;
const rom EXPORT[] = { { "epr-19061a.15", 0xc0aebab2, MAINCPU, 0x000000, WORD32 }, { "epr-19062a.16", 0xcdf597e8, MAINCPU, 0x000002, WORD32 } };
const rom USA[] = { { "epr-19059a.15", 0x25478257, MAINCPU, 0x000000, WORD32 }, { "epr-19060a.16", 0xc48906b2, MAINCPU, 0x000002, WORD32 } };
const rom JAPAN[] = { { "epr-19046a.15", 0x75be7b7a, MAINCPU, 0x000000, WORD32 }, { "epr-19047a.16", 0x1f5541e2, MAINCPU, 0x000002, WORD32 } };
const program PROGRAMS[] = { { "Export", EXPORT, 2 }, { "USA", USA, 2 }, { "Japan", JAPAN, 2 } };
const rom ROMS[] = {
	{ "mpr-19050.11", 0xe6af2b61, MAIN_DATA, 0x000000, WORD32 },
	{ "mpr-19051.12", 0x14b88961, MAIN_DATA, 0x000002, WORD32 },
	{ "mpr-19048.9", 0x02180215, MAIN_DATA, 0x800000, WORD32 },
	{ "mpr-19049.10", 0xdb7eecd6, MAIN_DATA, 0x800002, WORD32 },
	{ "mpr-19052.17", 0xd7f27216, POLYGONS, 0x000000, WORD32 },
	{ "mpr-19053.21", 0x1f328465, POLYGONS, 0x000002, WORD32 },
	{ "mpr-19055.27", 0x85a57d49, TEXTURES, 0x000000, WORD32 },
	{ "mpr-19054.25", 0x05366277, TEXTURES, 0x000002, WORD32 },
	{ "mpr-19056.31", 0x22a22918, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-19057.32", 0x64809438, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-19058.34", 0xe237c11c, SAMPLES, 0x400000, WORDSWAP },
};
info make()
{
	info g{};
	g.id = "lastbrnx"; g.title = "Last Bronx"; g.exe = "lastbronx"; g.zip = "lastbrnx.zip"; g.pref_name = "Last Bronx Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x800000, 0x800000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.programs = PROGRAMS; g.n_programs = 3;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.geo_mesh = true;
	g.settings = arcade_settings::eeprom_s32; g.free_play_coin = 26;
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Guard";
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
