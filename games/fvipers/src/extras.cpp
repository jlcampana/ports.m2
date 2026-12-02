// Fighting Vipers: Extras (los personajes ocultos del arcade, con casilla propia). docs/worklog.md.
//
// Las fichas de los jugadores (0x500804, 0x500808) llevan el id en +0x1b0 (+0x1b1 el elegido). Ids: 0
// Jane, 1 Grace, 2 Honey, 3 Tokio, 4 Bahn, 5 Picky, 6 Raxel, 7 Sanman, 8 Mahler, 9 B.M., 10 Sonic (un
// modelo oculto en la ROM del arcade, con logotipo de selección pero sin nombre en el marcador).
//
// La rejilla de la selección es una tabla de la ROM de datos (0x64252a4: Grace, Bahn, Raxel, Tokio,
// Sanman, Jane, Honey, Picky; el índice máximo en 0x64252ae, 7). Con la opción pasa a 0x020f5300
// (libre) con Mahler, B.M. y Sonic detrás de Picky y el máximo a 10: se cambia el desplazamiento de
// las 29 instrucciones que leen la tabla y las 11 que leen el máximo. Las casillas van cada 7 columnas
// de tiles desde la 3 (retratos de 7 x 9 tiles en 0x1005200): con 11, a 5 (las 9 "mulo 7" de la
// selección; los retratos se pisan dos columnas). Los gráficos de cada id (0x642557c normal,
// 0x642553c resaltado) de los tres pasan a uno nuestro: el 0x3f0 (libre en la tabla 0x6450300), su
// registro en 0x020f5400, 7 x 9 tiles 0x3f80.. (el bloque 0x7f, libre en la selección; paleta 0x7f,
// con nuestros colores) con una "?" dibujada aquí, nada de la ROM.
#include "game/game.h"
#include "machine/model2a.h"
#include "game/portrait.h"

namespace fvipers {

constexpr uint32_t TABLE = 0x64252a4, MAX = 0x64252ae, NEW_TABLE = 0x020f5300, NEW_MAX = 0x020f5310;
const uint8_t GRID[] = { 1, 4, 6, 3, 7, 0, 2, 5, 8, 9, 10 };
const uint32_t READ_TABLE[] = { 0x37fac, 0x382a4, 0x382b0, 0x383b0, 0x383bc, 0x384b8, 0x38514, 0x38560, 0x385ac, 0x38628,
	0x38648, 0x3891c, 0x3895c, 0x38a10, 0x38a50, 0x38b4c, 0x38ebc, 0x39104, 0x3934c, 0x39598, 0x39818, 0x39a78, 0x39af0,
	0x39e6c, 0x3a0b4, 0x3a2fc, 0x3a548, 0x3a7c8, 0x3aa28 };
const uint32_t READ_MAX[] = { 0x37f9c, 0x38498, 0x384a8, 0x384f4, 0x38504, 0x3854c, 0x38598, 0x3876c, 0x38800, 0x38e38, 0x39de8 };
const uint32_t STRIDE[] = { 0x37fc0, 0x384c8, 0x38524, 0x38570, 0x385bc, 0x38728, 0x38730, 0x387bc, 0x387c4 };

// main_data: las direcciones del i960 0x02000000.. y 0x06000000.. (su mitad alta)
uint32_t data_off(uint32_t a) { return a >= 0x06000000 ? a - 0x06000000 + 0x1000000 : a - 0x02000000; }

constexpr uint32_t GFX = 0x3f0, GFX_TABLE = 0x6450300, RECORD = 0x020f5400, TILE0 = 0x3f80, PAL = 0x7f, W = 7, H = 9;
const uint32_t GFX_BY_ID[2] = { 0x642557c, 0x642553c };
const uint8_t SECRET_IDS[] = { 8, 9, 10 };
extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "secret_characters", "Secret characters",
	  "The arcade's hidden fighters as fighters of their own: Mahler, B.M. and the Sonic model hidden in the arcade's "
	  "program get places at the player select, after Picky.",
	  { "Off", "On" }, 1 },
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 1;

void apply(model2a &m, bool on)
{
	auto d32 = [&](uint32_t a, uint32_t v) { for (int i = 0; i < 4; i++) m.set_data8(data_off(a) + i, uint8_t(v >> (8 * i))); };
	auto rd32 = [&](uint32_t a) { uint32_t v = 0; for (int i = 0; i < 4; i++) v |= uint32_t(m.data8(data_off(a) + i)) << (8 * i); return v; };
	static uint32_t original[2][3];
	static bool kept = false;
	if (!kept) { for (int t = 0; t < 2; t++) for (int i = 0; i < 3; i++) original[t][i] = rd32(GFX_BY_ID[t] + 4 * SECRET_IDS[i]); kept = true; }
	if (on) {
		for (size_t i = 0; i < sizeof GRID; i++) m.set_data8(data_off(NEW_TABLE) + uint32_t(i), GRID[i]);
		m.set_data8(data_off(NEW_MAX), uint8_t(sizeof GRID - 1));
		d32(GFX_TABLE + GFX * 4, RECORD);
		d32(RECORD, 0x8000 | 1u << 16); d32(RECORD + 4, H); d32(RECORD + 8, W);   // (base, modo 1: entradas de 16 bits)
		for (uint32_t i = 0; i < W * H; i++) { m.set_data8(data_off(RECORD) + 12 + 2 * i, uint8_t(TILE0 + i)); m.set_data8(data_off(RECORD) + 13 + 2 * i, uint8_t((TILE0 + i) >> 8)); }
	}
	for (int t = 0; t < 2; t++) for (int i = 0; i < 3; i++) d32(GFX_BY_ID[t] + 4 * SECRET_IDS[i], on ? GFX : original[t][i]);
	for (uint32_t a : READ_TABLE) m.set_rom32(a + 4, on ? NEW_TABLE : TABLE);
	for (uint32_t a : READ_MAX) m.set_rom32(a + 4, on ? NEW_MAX : MAX);
	for (uint32_t a : STRIDE) m.set_rom32(a, (m.rom32(a) & ~0x1fu) | (on ? 5u : 7u));
	m.rom_code_changed(0x37f00, 0x3ab00 - 0x37f00);
}

void tiles(model2a &m)
{
	m2portrait::draw(m, TILE0, int(W), int(H), [](int x, int y) { return m2portrait::question_mark(x, y, int(W), int(H)); },
					 m2portrait::QUESTION_COLOURS, 5);
}

void frame(model2a &m, const int *v)
{
	const bool on = v[0] == 1, now = m.rom32(READ_TABLE[0] + 4) == NEW_TABLE;
	if (on != now && m.rom32(READ_TABLE[0] + 4) == (on ? TABLE : NEW_TABLE)) apply(m, on);
	if (on) tiles(m);   // (solo si el bloque 0x7f está libre o ya es nuestro: m2portrait::draw)
}

// Pantalla ancha: las capas de tiles del fondo siguen a los lados (repitiendo su mapa) solo en combate (modo 9 en
// 0x500030): en la selección, que también tiene una ventana 3D a todo lo ancho, se repetían sus retratos
bool wide_2d(model2a &m) { return m.peek8(0x500030) == 9; }

// Display > Stage, la sala de entrenamiento: solo en una partida (0x500018: 6, rondas y sus presentaciones incluidas;
// 0x500030 cambia entre rondas) o en un combate de la demo (0x500030: 10); no en el ranking (15), que también tiene
// luchadores sobre un escenario
bool in_fight(model2a &m) { return m.peek8(0x500018) == 6 || m.peek8(0x500030) == 10; }

} // namespace fvipers
