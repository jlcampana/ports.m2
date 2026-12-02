// Cyber Troopers Virtual-On (SEGA AM3, 1995; MAME "von", Model 2B CRX). ROM_START( von ) de MAME: Export
// (la base), USA o Japón (Revision B), el primero que esté entero en el zip. Cada mueble es un jugador
// con dos palancas (la izquierda en IN1, la derecha en IN2, cada una con disparo y turbo); el versus
// entre dos jugadores es con dos placas enlazadas ("Twin"): aquí, contra la CPU.
#include "game/game.h"

namespace {
using namespace game;
const rom EXPORT[] = { { "epr-18832.15", 0xb900c332, MAINCPU, 0x000000, WORD32 }, { "epr-18833.16", 0xc793c638, MAINCPU, 0x000002, WORD32 } };
const rom USA[] = { { "epr-18828b.15", 0x6499cc59, MAINCPU, 0x000000, WORD32 }, { "epr-18829b.16", 0x0053b10f, MAINCPU, 0x000002, WORD32 } };
const rom JAPAN[] = { { "epr-18664b.15", 0x27d0172c, MAINCPU, 0x000000, WORD32 }, { "epr-18665b.16", 0x2f0142ee, MAINCPU, 0x000002, WORD32 } };
const program PROGRAMS[] = { { "Export", EXPORT, 2 }, { "USA", USA, 2 }, { "Japan", JAPAN, 2 } };
const rom ROMS[] = {
	{ "epr-18666.13", 0x66edb432, MAINCPU, 0x100000, WORD32 },
	{ "epr-18667.14", 0xb593d31f, MAINCPU, 0x100002, WORD32 },
	{ "mpr-18648.11", 0x2edbe489, MAIN_DATA, 0x000000, WORD32 },
	{ "mpr-18649.12", 0xe68c5aa6, MAIN_DATA, 0x000002, WORD32 },
	{ "mpr-18650.9", 0x89a855b9, MAIN_DATA, 0x800000, WORD32 },
	{ "mpr-18651.10", 0xf4c23107, MAIN_DATA, 0x800002, WORD32 },
	{ "mpr-18662.29", 0xa33d3335, COPRO_DATA, 0x000000, WORD32 },
	{ "mpr-18663.30", 0xea74a641, COPRO_DATA, 0x000002, WORD32 },
	{ "mpr-18654.17", 0x6a0caf29, POLYGONS, 0x000000, WORD32 },
	{ "mpr-18655.21", 0xa4293e78, POLYGONS, 0x000002, WORD32 },
	{ "mpr-18656.18", 0xb4f51e76, POLYGONS, 0x800000, WORD32 },
	{ "mpr-18657.22", 0xa9be4674, POLYGONS, 0x800002, WORD32 },
	{ "mpr-18660.27", 0xe53663e5, TEXTURES, 0x000000, WORD32 },
	{ "mpr-18658.25", 0x3d0fcd01, TEXTURES, 0x000002, WORD32 },
	{ "mpr-18661.28", 0x52b50410, TEXTURES, 0x800000, WORD32 },
	{ "mpr-18659.26", 0x27aa8ae2, TEXTURES, 0x800002, WORD32 },
	{ "epr-18670.31", 0x3e715f76, AUDIOCPU, 0x000000, WORDSWAP },
	{ "mpr-18652.32", 0x037eee53, SAMPLES, 0x000000, WORDSWAP },
	{ "mpr-18653.34", 0x9ec3e7bf, SAMPLES, 0x400000, WORDSWAP },
};
info make()
{
	info g{};
	g.id = "von"; g.title = "Cyber Troopers Virtual-On"; g.exe = "virtualon"; g.zip = "von.zip"; g.pref_name = "Virtual-On Recomp";
	const uint32_t sizes[N_REGIONS] = { 0x200000, 0x2000000, 0x800000, 0x1000000, 0x1000000, 0x80000, 0x800000, 0x40000, 0x80000, 0x200000 };
	for (int i = 0; i < N_REGIONS; i++) g.region_size[i] = sizes[i];
	g.erase_ff = (1u << TEXTURES) | (1u << POLYGONS);   // (ROMREGION_ERASEFF en las dos)
	g.programs = PROGRAMS; g.n_programs = 3;
	g.roms = ROMS; g.n_roms = int(sizeof ROMS / sizeof ROMS[0]);
	g.buttons[0] = "Shot"; g.buttons[1] = "Turbo"; g.buttons[2] = "Unused";
	g.twin_stick = true;
	// los ajustes del modo test en la EEPROM: el bloque "SEGAMSB4" de AM3 (como el "S32Ai!" de Last Bronx), su suma
	// sobre 0x0c-0x31, la copia en 0x3c; COIN/CREDIT SETTING en 0x24 (#27 FREE PLAY). Encontrados cambiando el
	// ajuste en el modo test y comparando la EEPROM; la tabla de la suma se busca en el programa
	g.settings = arcade_settings::eeprom_block; g.free_play_coin = 26;
	// (COIN/CREDIT SETTING: the test mode writes it to 0x24 and 0x2a; the game plays by 0x2a's. Found setting #3 in
	// the test mode, leaving it and comparing the EEPROM; the sum checked against the game's)
	g.eeprom = { "SEGAMSB4", 0, 0x08, 0x0c, 38, 0x3c, 0x24, 0x2a, 0x502400 };
	g.start_coin = true;
	// (and its copy in backup RAM, the one the game reads while it's good: its sum found by trying every range)
	g.backup_block = { "SEGA.AM#3.VRON.", 0, 0x14, 0x16, 34, 0x20c, 0x2a, 0x30 };
	return g;
}
}

const game::info &game::get() { static const info g = make(); return g; }
