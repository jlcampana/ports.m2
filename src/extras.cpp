// Sonic the Fighters: Extras (los personajes ocultos del arcade). docs/worklog.md.
//
// La rejilla de la selección es una tabla de la ROM (0xdacac, 8 bytes: el id de cada casilla; el
// índice máximo en 0xdacb4): Sonic, Tails, Fang, Bean, Bark, Espio, Amy, Knuckles. La selección
// dibuja el nombre de cada casilla desde el id (0xdaf3c[id]) y el jugador se queda con ese id
// (ficha del jugador +0x1b0, copia en +0x1b1). Los jefes del arcade se juegan bien con su id: 3
// Metal Sonic, 8 y 9 Dr. Eggman, 11 el robot de Eggman (EGG_ROB1). Aquí se pone el elegido en la
// casilla elegida, en la ROM en memoria; con la opción apagada, la tabla vuelve a ser la original.
#include "game/game.h"
#include "machine/model2a.h"

namespace sfight {

constexpr uint32_t SELECT_TABLE = 0xdacac;
const uint8_t SECRET_ID[] = { 0, 3, 8, 11 };   // (0: ninguno)

extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "secret_character", "Secret character",
	  "Play as one of the arcade's bosses: it takes the place of the fighter chosen below at the player select "
	  "(for both players).",
	  { "Off", "Metal Sonic", "Dr. Eggman", "Eggman's robot" }, 0 },
	{ "secret_slot", "Secret character's place",
	  "The fighter whose place at the player select the secret character takes.",
	  { "Sonic", "Tails", "Fang", "Bean", "Bark", "Espio", "Amy", "Knuckles" }, 3 },
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 2;

void frame(model2a &m, const int *v)
{
	static uint8_t original[8];
	static bool saved = false;
	if (!saved) { for (int i = 0; i < 8; i++) original[i] = m.rom8(SELECT_TABLE + i); saved = true; }
	const int who = v[0] >= 0 && v[0] < 4 ? v[0] : 0, slot = v[1] & 7;
	for (int i = 0; i < 8; i++) {
		const uint8_t want = (who && i == slot) ? SECRET_ID[who] : original[i];
		if (m.rom8(SELECT_TABLE + i) != want) m.set_rom8(SELECT_TABLE + i, want);
	}
}

} // namespace sfight
