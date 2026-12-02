// El set de MAME del juego (game::get(): sus ROMs), leído del zip del jugador: cada ROM comprobada
// por CRC y colocada en las regiones que monta el driver de MAME (sega/model2.cpp, ROM_START del
// juego). El programa es la primera versión completa que haya en el zip.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "../game/game.h"

namespace romset {

// las regiones son las del juego (src/game/game.h)
using enum game::region_id;
using region_id = game::region_id;

const char *region_name(int r);

struct rom_status
{
	std::string name;
	uint32_t crc;
	int region;
	uint32_t offset;
	enum { OK, MISSING, WRONG, DAMAGED } state;
};

struct result
{
	bool ok = false;
	std::string error;                  // what's missing or wrong, for the player
	std::vector<uint8_t> regions[N_REGIONS];
	std::vector<rom_status> roms;       // the checklist, one line per ROM
	const char *version = "";           // versión del programa cargada (game::program::label)
	int program = 0;                    // y su índice en game::info::programs
	std::string path;                   // el zip
};

result load(const std::string &zip);
// La versión del programa que load prefiere (game::program::label; nullptr: la primera completa en el zip): sus ROMs
// pueden estar en el zip o en otro set del juego junto a él (game::info::zip, alt_zips)
void prefer(const char *label);
// Las versiones que load encontraría completas para este zip (una por game::info::programs)
std::vector<bool> versions(const std::string &zip);

} // namespace romset
