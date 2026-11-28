// Retratos propios para casillas nuevas de la selección (los "?" de los personajes secretos):
// tiles de 8x8 a 4 bits en la RAM de caracteres de los tiles (System 24) y su paleta, escritos
// cada frame por el gancho del juego. Solo se escriben si el bloque de tiles está vacío o ya es
// nuestro: si el juego carga algo ahí, se deja en paz. Un bloque son 128 tiles; el color de un
// tile es el número de su bloque (bits 7-14 de la entrada del mapa), así que la paleta del bloque
// es solo de esos tiles.
#pragma once
#include "machine/model2a.h"
#include <cstdint>
#include <functional>

namespace m2portrait {

// pixel(x, y): la pluma (0 transparente .. 15) del retrato de w x h tiles en ese punto. true si los tiles son
// nuestros (escritos o ya estaban); false si el juego usa el bloque (no se escribe nada)
inline bool draw(model2a &m, uint32_t tile0, int w, int h, const std::function<uint8_t(int, int)> &pixel,
				 const uint16_t *colours, int n_colours)
{
	const int n = w * h;
	auto row_word = [&](int t, int r) {
		uint32_t bits = 0;
		for (int x = 0; x < 8; x++) bits |= uint32_t(pixel((t % w) * 8 + x, (t / w) * 8 + r) & 15) << (28 - 4 * x);
		return (bits >> 16) | (bits << 16);   // (los 4 primeros píxeles en la palabra baja)
	};
	auto addr = [&](int t, int r) { return 0x01080000u + ((tile0 + uint32_t(t)) * 16 + uint32_t(r) * 2) * 2; };
	for (int t = 0; t < n; t++)
		for (int r = 0; r < 8; r++) {
			const uint32_t now = m.peek32(addr(t, r));
			if (now && now != row_word(t, r)) return false;   // (el juego usa el bloque: no es nuestro)
		}
	for (int t = 0; t < n; t++)
		for (int r = 0; r < 8; r++)
			if (m.peek32(addr(t, r)) != row_word(t, r)) m.poke32(addr(t, r), row_word(t, r));
	const uint32_t pal = tile0 >> 7;
	for (int i = 0; i < n_colours; i++) {
		const uint32_t a = 0x01800000 + (pal * 16 + uint32_t(i)) * 2, sh = (a & 2) * 8, wd = m.peek32(a & ~3u);
		if ((wd >> sh & 0xffff) != colours[i]) m.poke32(a & ~3u, (wd & ~(0xffffu << sh)) | uint32_t(colours[i]) << sh);
	}
	return true;
}

// Una "?" (12 x 12 puntos de 4 píxeles) con borde y sombra en un retrato de w x h tiles: plumas 1 fondo,
// 2 borde, 3 la "?", 4 su sombra
inline uint8_t question_mark(int x, int y, int w, int h)
{
	static const char *const Q[12] = {
		"            ", "    ####    ", "   ######   ", "  ###  ###  ", "       ###  ", "      ###   ",
		"     ###    ", "     ##     ", "     ##     ", "            ", "     ##     ", "            ",
	};
	if (x < 2 || y < 2 || x > w * 8 - 3 || y > h * 8 - 3) return 2;
	const int ox = (w * 8 - 48) / 2, oy = (h * 8 - 48) / 2;
	auto at = [&](int px, int py) {
		if (px < ox || py < oy) return false;
		const int cx = (px - ox) / 4, cy = (py - oy) / 4;
		return cx < 12 && cy < 12 && Q[cy][cx] == '#';
	};
	if (at(x, y)) return 3;
	if (at(x - 4, y - 4)) return 4;
	return 1;
}

// los colores (xBBBBBGGGGGRRRRR): transparente, fondo azul oscuro, borde gris claro, "?" amarilla, sombra
constexpr uint16_t QUESTION_COLOURS[5] = { 0x0000, 0x2483, 0x6318, 0x139f, 0x0842 };

} // namespace m2portrait
