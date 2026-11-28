// Last Bronx: Extras (docs/worklog.md). Las fichas de los jugadores: 0x56b9c0 + jugador * 0x60.
//
// Red Eye, el jefe final. El código del arcade (→→←←↑↓↑↓↑↓ en la selección y el luchador elegido es Red
// Eye) solo funciona si 0x56bd90 vale 1, que el juego calcula de los contadores de la RAM con batería
// (los 8 luchadores con el juego acabado). Modos: con el código (0x56bd90 = 1 cada frame); el jugador 1 /
// 2 / los dos siempre Red Eye (su marca del código, +0x54); o su casilla propia en la selección.
//
// La casilla propia: la selección es una rejilla de 2 x 4 (el cursor, 0-7, en +0x8 de la ficha en el
// estado 4; izquierda y derecha cambian el bit 0, arriba y abajo suman 6 o 2 módulo 8) y el luchador es
// 0x502b80[cursor] (una tabla de la sección de datos en RAM; detrás hay otros datos). Las 3 instrucciones
// que traducen el cursor (0x24b5c, 0x24fdc, 0x250a4) pasan a leer una tabla nuestra en la ROM en memoria
// (0x1fff00: las 8 y Red Eye, id 8, en el 8 y el 9); el cursor llega al 8 con la derecha desde el 7 (abajo
// a la derecha) y vuelve con la izquierda, tras el frame (el juego no hace nada con esas pulsaciones ahí;
// un 9, la derecha estando en el 8, vuelve al 8). La rejilla la dibuja 0x265dc con su tabla de siempre; la
// casilla 8 la dibujamos a la derecha de la última (capa 2, columna 39, filas 35-45: 8 x 11 tiles) con una
// "?" nuestra en el bloque de caracteres 0x7f (m2portrait), mientras alguien elige; y el marcador 1P/2P
// (6 x 3 tiles de la capa 0, columna 0x502c28[cursor & 1], fila (cursor >> 1) * 11 + 3 u 8), que para el
// 8 iría a una quinta fila que no se ve, se lleva junto a la "?" (columna 47). Red Eye no tiene retrato (su
// gráfico en 0x502ba0[8] es solo su nombre).
//
// Armas de broma: el truco del arcade (Start 13 veces en la selección y elegir: el contador +0x4c de la
// ficha, que 0x25188 compara con 13) hecho para los jugadores elegidos, cada frame.
#include "game/game.h"
#include "game/portrait.h"
#include "machine/model2a.h"

namespace lb {

extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "red_eye", "Red Eye (final boss)",
	  "Play as the final boss. Own place: his own place at the player select, right of the last fighter (a \"?\"). "
	  "With the code: as an arcade where the game was beaten with all 8 fighters; at the player select, Right, "
	  "Right, Left, Left, Up, Down, Up, Down, Up, Down (he laughs), then whoever you pick is Red Eye. Player 1 / 2 "
	  "/ Both: that player is always Red Eye. The arcade's records aren't changed.",
	  { "Off", "With the code", "Player 1, always", "Player 2, always", "Both, always", "Own place at the select" }, 5 },
	{ "joke_weapons", "Joke weapons",
	  "The arcade's trick (press Start 13 times at the player select, then pick): a joke weapon instead of the "
	  "real one, a toy bullet train, ears of corn, a frozen tuna... Only the look changes. Off: the trick still "
	  "works by hand.",
	  { "Off", "Player 1", "Player 2", "Both" }, 0 },
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 2;

namespace {
const int RED_EYE_MODES[6] = { 0, 1, 1 | 2, 1 | 4, 1 | 2 | 4, 1 | 8 };   // (bit 0 desbloqueado, 1 y 2 los jugadores, 3 su casilla)
constexpr uint32_t BLOCK = 0x56b9c0, TABLE = 0x502b80, NEW_TABLE = 0x1fff00, TILE0 = 0x3f80, W = 8, H = 11;
constexpr uint32_t READS[3] = { 0x24b5c, 0x24fdc, 0x250a4 };
uint8_t prev_in[2] = { 0xff, 0xff };
bool marker_moved[2] = {};

int mode(const int *v) { return v[0] >= 0 && v[0] < 6 ? RED_EYE_MODES[v[0]] : 0; }

// la tabla del cursor: la nuestra (con Red Eye) o la del juego
void place_table(model2a &m, bool on)
{
	const uint32_t now = m.rom32(READS[0] + 4);
	if ((now == NEW_TABLE) == on || now != (on ? TABLE : NEW_TABLE)) return;
	if (on) {
		static const uint8_t GRID[10] = { 4, 1, 2, 5, 7, 0, 6, 3, 8, 8 };
		for (int i = 0; i < 10; i++) m.set_rom32(NEW_TABLE + 4 * i, GRID[i]);
	}
	for (uint32_t a : READS) m.set_rom32(a + 4, on ? NEW_TABLE : TABLE);
	m.rom_code_changed(0x24b00, 0x600);
}

uint16_t tile_entry(model2a &m, uint32_t layer, uint32_t row, uint32_t col)
{
	const uint32_t a = 0x01000000 + layer * 0x2000 + (row * 64 + col) * 2;
	return uint16_t(m.peek32(a & ~3u) >> ((a & 2) * 8));
}
void set_tile_entry(model2a &m, uint32_t layer, uint32_t row, uint32_t col, uint16_t e)
{
	const uint32_t a = 0x01000000 + layer * 0x2000 + (row * 64 + col) * 2, sh = (a & 2) * 8, w = m.peek32(a & ~3u);
	if ((w >> sh & 0xffff) != e) m.poke32(a & ~3u, (w & ~(0xffffu << sh)) | uint32_t(e) << sh);
}
}

void frame(model2a &m, const int *v)
{
	const int re = mode(v);
	if (re & 1) m.poke32(0x56bd90, 1);
	if (re & 2) m.poke32(BLOCK + 0x54, 1);
	if (re & 4) m.poke32(BLOCK + 0x60 + 0x54, 1);
	for (int p = 0; p < 2; p++)
		if (v[1] >> p & 1) m.poke32(BLOCK + 0x60 * p + 0x4c, 13);
	place_table(m, (re & 8) != 0);
	if (!(re & 8)) return;
	// la casilla "?" mientras alguien elige (sus tiles, si el bloque 0x7f está libre o ya es nuestro)
	// (solo jugadores activos, +0 = 1, en el estado 4: la ficha de la CPU puede quedarse en 4 durante el combate)
	auto choosing = [&](uint32_t b) { return m.peek32(b) == 1 && m.peek32(b + 4) == 4; };
	if (!choosing(BLOCK) && !choosing(BLOCK + 0x60)) return;
	if (!m2portrait::draw(m, TILE0, int(W), int(H), [](int x, int y) { return m2portrait::question_mark(x, y, int(W), int(H)); },
						  m2portrait::QUESTION_COLOURS, 5))
		return;   // (el juego usa el bloque 0x7f: ni tiles ni casilla)
	for (uint32_t y = 0; y < H; y++)
		for (uint32_t x = 0; x < W; x++) {
			const uint16_t prio = uint16_t(tile_entry(m, 2, 35 + y, 38) & 0x8000);   // (la prioridad de la casilla de al lado)
			set_tile_entry(m, 2, 35 + y, 39 + x, uint16_t(prio | (TILE0 + y * W + x)));
		}
}

void frame_after(model2a &m, const int *v)
{
	if (!(mode(v) & 8)) return;
	for (int p = 0; p < 2; p++) {
		const uint32_t blk = BLOCK + 0x60 * uint32_t(p);
		const uint8_t in = m.player_input(p);
		if (m.peek32(blk) != 1 || m.peek32(blk + 4) != 4) { prev_in[p] = 0xff; marker_moved[p] = false; continue; }
		const bool right = !(in & 0x40), left = !(in & 0x80);
		const bool was_right = !(prev_in[p] & 0x40), was_left = !(prev_in[p] & 0x80);
		const uint32_t cur = m.peek32(blk + 8);
		if (cur == 9) m.poke32(blk + 8, 8);
		else if (right && !was_right && cur == 7) m.poke32(blk + 8, 8);
		else if (left && !was_left && cur == 8) m.poke32(blk + 8, 7);
		prev_in[p] = in;
		// el marcador del jugador junto a la "?"
		const uint32_t base = p ? 8 : 3, src = 4 * 11 + base, dst = 3 * 11 + base;
		if (m.peek32(blk + 8) == 8) {
			for (uint32_t y = 0; y < 3; y++)
				for (uint32_t x = 0; x < 6; x++) {
					set_tile_entry(m, 0, dst + y, 47 + x, tile_entry(m, 0, src + y, 20 + x));
					set_tile_entry(m, 0, src + y, 20 + x, 0);
				}
			marker_moved[p] = true;
		} else if (marker_moved[p]) {
			for (uint32_t y = 0; y < 3; y++) for (uint32_t x = 0; x < 6; x++) set_tile_entry(m, 0, dst + y, 47 + x, 0);
			marker_moved[p] = false;
		}
	}
}

// Pantalla ancha: las capas de tiles del fondo siguen a los lados solo cuando hay un escenario (como en VF2: el
// scroll del fondo, la palabra 0x5006 de la RAM de tiles, distinto de 0 y sin el bit 15). En la selección, que
// también tiene una ventana 3D a todo lo ancho, se repetía su panel.
bool wide_2d(model2a &m)
{
	const uint32_t a = 0x01000000 + 0x5006 * 2;
	const uint16_t bd = uint16_t(m.peek32(a & ~3u) >> ((a & 2) * 8));
	return bd != 0 && !(bd & 0x8000);
}

} // namespace lb
