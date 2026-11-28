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
// colores (xBBBBBGGGGGRRRRR): 0 transparente, 1 fondo, 2 borde, 3 la "?", 4 su sombra
const uint16_t COLOURS[5] = { 0x0000, 0x2483, 0x6318, 0x139f, 0x0842 };
// la "?" en 12 x 12, cada punto 4 x 4 píxeles del retrato (48 x 48)
const char *const QMARK[12] = {
	"            ",
	"    ####    ",
	"   ######   ",
	"  ###  ###  ",
	"       ###  ",
	"      ###   ",
	"     ###    ",
	"     ##     ",
	"     ##     ",
	"            ",
	"     ##     ",
	"            ",
};
uint8_t pixel(int x, int y)
{
	if (x < 2 || y < 2 || x > 45 || y > 45) return 2;   // el borde
	const int qx = x / 4, qy = y / 4;
	if (QMARK[qy][qx] == '#') return 3;
	if (qx > 0 && qy > 0 && QMARK[qy - 1][qx - 1] == '#') return 4;   // la sombra, abajo a la derecha
	return 1;
}
uint32_t tile_row(int t, int r)   // una fila de un tile (8 píxeles de 4 bits; el primero en los bits altos)
{
	const int tx = t % 6, ty = t / 6;
	uint32_t bits = 0;
	for (int x = 0; x < 8; x++) bits |= uint32_t(pixel(tx * 8 + x, ty * 8 + r)) << (28 - 4 * x);
	return bits;
}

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

// los tiles y la paleta, mientras la opción está puesta (la selección los puede haber pisado al cargar)
void secret_tiles(model2a &m)
{
	for (int t = 0; t < 36; t++)
		for (int r = 0; r < 8; r++) {
			const uint32_t bits = tile_row(t, r), a = 0x01080000 + ((TILE0 + t) * 16 + r * 2) * 2;
			const uint32_t want = (bits >> 16) | (bits << 16);   // (la mitad alta, los 4 primeros píxeles, en la palabra baja)
			if (m.peek32(a) != want) m.poke32(a, want);
		}
	for (int i = 0; i < 5; i++) {
		const uint32_t a = 0x01800000 + (PAL * 16 + i) * 2;
		if ((m.peek32(a & ~3u) >> ((a & 2) * 8) & 0xffff) != COLOURS[i]) {
			const uint32_t w = m.peek32(a & ~3u), sh = (a & 2) * 8;
			m.poke32(a & ~3u, (w & ~(0xffffu << sh)) | uint32_t(COLOURS[i]) << sh);
		}
	}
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

} // namespace sfight
