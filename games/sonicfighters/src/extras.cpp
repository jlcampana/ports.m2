// Sonic the Fighters: Extras (los personajes ocultos del arcade). docs/worklog.md.
//
// La rejilla de la selección es una tabla de la ROM (0xdacac, 8 bytes: el id de cada casilla; el
// índice máximo en 0xdacb4, justo detrás): Sonic, Tails, Fang, Bean, Bark, Espio, Amy, Knuckles. Los
// jefes del arcade se juegan bien con su id (3 Metal Sonic, 8 Dr. Eggman, 11 su robot, EGG_ROB1).
// Con la opción, la tabla pasa a 0x1fff00 (libre en la región del programa) con las tres casillas
// detrás de Knuckles y su máximo a 10: se cambia el desplazamiento de las 25 instrucciones que leen
// la tabla y las 9 que leen el máximo. Las casillas van cada 7 columnas de tiles desde la 3 (los
// retratos, 6x6 tiles, en 0x1005380 + col*2; el marcador 1P/2P en 0x1001380, col 2): con 11 caben a
// 5 columnas (las 9 "mulo 7" de la selección a "mulo 5"; los retratos se pisan una columna). Todo en
// la ROM en memoria; el recompilador rehace lo que cambia (model2a::rom_code_changed).
#include "game/game.h"
#include "machine/model2a.h"
#include "game/portrait.h"

namespace sfight {

constexpr uint32_t TABLE = 0xdacac, MAX = 0xdacb4, NEW_TABLE = 0x1fff00, NEW_MAX = 0x1fff10;
const uint8_t GRID[] = { 0, 1, 4, 10, 5, 7, 2, 6, 3, 8, 11 };   // las 8 del arcade, Metal Sonic, Dr. Eggman, su robot
// las instrucciones que leen la tabla (su desplazamiento, la palabra siguiente) y el máximo
const uint32_t READ_TABLE[] = { 0x35414, 0x35640, 0x3564c, 0x356c0, 0x356cc, 0x35930, 0x35970, 0x35a20, 0x35a60,
	0x35af0, 0x35b4c, 0x35c1c, 0x35f20, 0x36124, 0x36318, 0x36520, 0x3674c, 0x36958, 0x36c3c, 0x36f4c, 0x37150,
	0x37344, 0x3754c, 0x37778, 0x37984 };
const uint32_t READ_MAX[] = { 0x35404, 0x35724, 0x35734, 0x3576c, 0x3577c, 0x35844, 0x358d8, 0x35ec4, 0x36ef0 };
// "mulo 7,x,y" de la selección (el literal en los 5 bits bajos)
const uint32_t STRIDE[] = { 0x3542c, 0x35800, 0x35808, 0x35894, 0x3589c, 0x35b04, 0x35b60, 0x369ac, 0x379d8 };

extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "secret_characters", "Secret characters",
	  "The arcade's bosses as fighters of their own: Metal Sonic, Dr. Eggman and his robot get places at the player "
	  "select, after Knuckles.",
	  { "Off", "On" }, 1 },
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 1;

// ---- el retrato de los secretos: una "?" nuestra (nada de la ROM) ----
// Los ids 3, 8 y 11 no tienen retrato pequeño (su lista de fotogramas, 0xdaf3c[id], es la de Sonic). Se les
// da una lista nueva (0x1fff40, en la ROM del programa en memoria) con el gráfico 0x3f0, libre: su puntero
// en la tabla de gráficos (0x6480300 + g*4, main_data 0x1480300) lleva a un registro nuestro en main_data
// 0xf4000 (libre): base 0x8000, 6 x 6 entradas, los tiles 0x3f80-0x3fa3 de la RAM de caracteres (el
// bloque 0x7f, libre en la selección; su paleta es la 0x7f, que escribimos con nuestros colores).
constexpr uint32_t FRAMES = 0x1fff40, GFX = 0x3f0, GFX_TABLE = 0x1480300, RECORD = 0xf4000, TILE0 = 0x3f80, PAL = 0x7f;
constexpr uint32_t PTR_TABLE = 0xdaf3c;
const uint8_t SECRET_IDS[] = { 3, 8, 11 };
void secret_portraits(model2a &m, bool on)
{
	if (on) {
		// la lista de fotogramas, el gráfico y su registro
		for (int i = 0; i < 32; i++) { m.set_rom8(FRAMES + 2 * i, uint8_t(GFX)); m.set_rom8(FRAMES + 2 * i + 1, uint8_t(GFX >> 8)); }
		auto d32 = [&](uint32_t a, uint32_t v) { for (int i = 0; i < 4; i++) m.set_data8(a + i, uint8_t(v >> (8 * i))); };
		d32(GFX_TABLE + GFX * 4, 0x02000000 + RECORD);
		d32(RECORD, 0x8000); d32(RECORD + 4, 6); d32(RECORD + 8, 6);
		for (int i = 0; i < 36; i++) { m.set_data8(RECORD + 12 + 2 * i, uint8_t(TILE0 + i)); m.set_data8(RECORD + 13 + 2 * i, uint8_t((TILE0 + i) >> 8)); }
	}
	for (uint8_t id : SECRET_IDS) m.set_rom32(PTR_TABLE + 4 * id, on ? FRAMES : m.rom32(PTR_TABLE + 0));   // (apagado: los de Sonic, como el arcade)
}

// los tiles y la paleta, mientras la opción está puesta (solo si el bloque 0x7f está libre o ya es nuestro)
void secret_tiles(model2a &m)
{
	m2portrait::draw(m, TILE0, 6, 6, [](int x, int y) { return m2portrait::question_mark(x, y, 6, 6); }, m2portrait::QUESTION_COLOURS, 5);
}

void frame(model2a &m, const int *v)
{
	if (v[0] == 1 && m.rom32(PTR_TABLE + 4 * 3) == FRAMES) secret_tiles(m);
	const bool on = v[0] == 1;
	if ((m.rom32(READ_TABLE[0] + 4) == NEW_TABLE) == on) return;   // (ya como se quiere)
	if (m.rom32(READ_TABLE[0] + 4) != (on ? TABLE : NEW_TABLE)) return;   // (no es el programa conocido)
	if (on) {
		for (size_t i = 0; i < sizeof GRID; i++) m.set_rom8(NEW_TABLE + uint32_t(i), GRID[i]);
		m.set_rom8(NEW_MAX, uint8_t(sizeof GRID - 1));
	}
	for (uint32_t a : READ_TABLE) m.set_rom32(a + 4, on ? NEW_TABLE : TABLE);
	for (uint32_t a : READ_MAX) m.set_rom32(a + 4, on ? NEW_MAX : MAX);
	for (uint32_t a : STRIDE) m.set_rom32(a, (m.rom32(a) & ~0x1fu) | (on ? 5u : 7u));
	secret_portraits(m, on);
	m.rom_code_changed(0x35400, 0x37a00 - 0x35400);
}

// Display > Stage, la sala de entrenamiento: solo en una partida (0x500018: 6, con 1 o 2 jugadores, rondas y sus
// presentaciones incluidas) o en los combates de la demo (8); 4 la selección, 5 la intro, 9 el ranking, que también
// tiene luchadores sobre un escenario. (0x500030 no: cambia entre rondas)
bool in_fight(model2a &m) { const uint8_t s = m.peek8(0x500018); return s == 6 || s == 8; }

} // namespace sfight
