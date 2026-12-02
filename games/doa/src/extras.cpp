// Dead or Alive: Extras. docs/worklog.md.
//
// Raidou: el juego ya trae su casilla. La selección monta su rejilla en RAM (0x557a90: 0, 4, 5, 8, 2, 12, 6,
// 1 y un 0xff) y, si la palabra 0x557a84 vale 1, le añade una novena casilla con Raidou (id 11) detrás de Gen
// Fu, con su retrato, su ficha y su distribución de columnas (0x14bcc). Aquí se pone a 1 cada frame.
//
// La región (Japón, EE. UU., Export) es el ajuste NATION del modo test (GAME MODE SETTINGS), en la imagen de
// la EEPROM en RAM, 0x54fd3e (0x89bb8); el juego lo toma de ahí: con EE. UU. o Export los textos (las fichas
// de la selección...) salen en inglés.
#include "game/game.h"
#include "machine/model2a.h"

namespace doa {

extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "raidou", "Raidou",
	  "The final boss as a fighter of his own: his place at the player select, right of Gen Fu (the game's own, "
	  "with his portrait).",
	  { "Off", "On" }, 1 },
	{ "region", "Region",
	  "The arcade's NATION setting: the language of the game's texts (the select's profiles...). Japan: in "
	  "Japanese; USA and Export: in English.",
	  { "Japan", "USA", "Export" }, 0 },   // (Japan by default: the user's wish, 2026-12-02)
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 2;

void frame(model2a &m, const int *v)
{
	// (las direcciones de la Rev. C; en las demás versiones, 0x20 antes: game.cpp, COIN_OTHERS)
	const uint32_t d = &m.program() == &game::get().programs[0] ? 0 : 0x20;
	if (v[0] == 1 && m.peek32(0x557a84 - d) != 1) m.poke32(0x557a84 - d, 1);
	if (v[1] >= 0 && v[1] <= 2 && m.peek8(0x54fd3e - d) != v[1]) m.poke8(0x54fd3e - d, uint8_t(v[1]));
}

} // namespace doa
