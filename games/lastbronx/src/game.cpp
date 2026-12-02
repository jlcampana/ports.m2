// Last Bronx / Tokyo Bangaichi (SEGA AM3, 1996; MAME "lastbrnx", Model 2B CRX): el primer juego que se
// portó (de vf2-recomp; luego el motor común salió de él). ROM_START( lastbrnx ) de MAME: Export rev. A
// (la base), USA o Japón, el primero que esté entero en el zip.
#include "game/game.h"

// (src/extras.cpp, solo en el juego y m2run; débiles para las herramientas que no lo enlazan)
namespace lb {
extern const game::option OPTIONS[] __attribute__((weak));
extern const int N_OPTIONS_EXT __attribute__((weak));
void frame(model2a &m, const int *v) __attribute__((weak));
void frame_after(model2a &m, const int *v) __attribute__((weak));
bool wide_2d(model2a &m) __attribute__((weak));
}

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
// Display > HUD at the edges (píxeles del arcade, medidos en un combate): las barras de energía (y 22-41; la del 1 en
// x 13-193, su marco exterior 4 px y el interior 2; la del 2 en x 302-482, 2 y 3), los nombres (y 48-62) y las líneas
// de abajo (el escenario y el tiempo total). Las WIN y el reloj se quedan en el centro.
const hud_zone HUD[] = {
	{ 13, 22, 194, 42, hud_move::stretch_left, 4, 2 },
	{ 302, 22, 483, 42, hud_move::stretch_right, 3, 2 },
	{ 0, 44, 136, 66, hud_move::left },
	{ 360, 44, 496, 66, hud_move::right },
	{ 0, 350, 248, 384, hud_move::left },
	{ 248, 350, 496, 384, hud_move::right },
};
// Display > Translucent trails: la textura de la estela de las armas (32x32 en texx 256, texy 928; translúcida: sus
// rayas, donde su alfa pasa de la mitad), encontrada quitando polígonos por textura en un golpe de Nagi
const info::texture_at TRAILS[] = { { 256, 928 } };
info make()
{
	info g{};
	g.id = "lastbrnx"; g.title = "Last Bronx"; g.exe = "lastbronx"; g.zip = "lastbrnx.zip"; g.pref_name = "Last Bronx Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x800000, 0x800000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.programs = PROGRAMS; g.n_programs = 3;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.geo_mesh = true;
	g.training_room = true;   // (Display > Stage)
	g.wide_mirror = true;
	g.hud_zones = HUD; g.n_hud_zones = int(sizeof HUD / sizeof HUD[0]);
	g.trail_textures = TRAILS; g.n_trail_textures = 1;   // (pantalla ancha: sin panoramas, los lados del fondo en espejo)
	g.settings = arcade_settings::eeprom_s32; g.free_play_coin = 26;
	g.buttons[0] = "Punch"; g.buttons[1] = "Kick"; g.buttons[2] = "Guard";
	// la intro de anime de Saturn (el vídeo del jugador, assets/video/intro.mpg; dist/extra/convert-intro.sh) con su
	// START TO SKIP en la letra del HUD del juego
	g.has_intro = true; g.intro_caption = true;
	g.extras_help = "This port's additions and the arcade's tricks: the Saturn anime intro, Red Eye playable and the joke weapons.";
	if (&lb::N_OPTIONS_EXT) { g.options = lb::OPTIONS; g.n_options = lb::N_OPTIONS_EXT; g.frame = lb::frame; g.frame_after = lb::frame_after; }
	if (lb::wide_2d) g.wide_2d = lb::wide_2d;
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
