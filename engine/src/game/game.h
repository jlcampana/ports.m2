// Lo que cada juego aporta al motor (ports.m2): su set de ROMs, sus nombres y sus particularidades
// de la placa. Cada repo de juego define game::get() (y el mapa del recompilador, i960rec::map_text)
// en sus propios .cpp; el motor no sabe de ningún juego en concreto.
#pragma once
#include <cstddef>
#include <cstdint>

namespace romset { struct result; }
class model2a;

namespace game {

// Las regiones de ROM, como las monta el driver model2 de MAME
enum region_id {
	MAINCPU,        // i960 program, 0x200000
	MAIN_DATA,      // i960 data ROMs, 0x2000000 (0x02000000 and 0x06000000 in the memory map)
	COPRO_DATA,     // datos del coprocesador (colisiones...): el SHARC los lee en 0x1c00000
	POLYGONS,       // model data for the geometrizer
	TEXTURES,       // unused bytes 0xff
	AUDIOCPU,       // 68000 sound program, 0x80000
	SAMPLES,        // SCSP samples, 0x800000
	COPRO_TABLES,   // (Model 2A: tablas del TGP; en 2B no hay, queda a cero)
	OTHER_DATA,     // (ídem)
	VIDEO_UNK,      // (ídem: tablas de la placa de vídeo de 2A)
	N_REGIONS
};

// ROM_LOAD32_WORD (16-bit halves of 32-bit words), ROM_LOAD16_WORD_SWAP, ROM_LOAD32_BYTE
enum load_kind { WORD32, WORDSWAP, BYTE32 };
struct rom { const char *name; uint32_t crc; region_id region; uint32_t offset; load_kind kind; };
// ROM_COPY(region, from, to, size), aplicado después de cargar
struct rom_copy { region_id region; uint32_t from, to, size; };
// Pantalla ancha, Display > HUD at the edges: una pieza del HUD (sus píxeles de las capas 2D, en coordenadas del arcade,
// x0..x1 e y0..y1 sin incluir los finales) llevada al borde de la imagen ancha. left/right: movida entera lo que se
// ensancha cada lado; stretch_left/right (una barra de energía): su extremo exterior (cap_out píxeles) al borde, el
// interior (cap_in) donde estaba y lo de en medio estirado entre los dos (la vida sigue siendo proporcional).
enum class hud_move : uint8_t { left, right, stretch_left, stretch_right };
// period: a stretched middle's pattern repeats every so many pixels (2: the game's half-transparent checks; Sonic the
// Fighters' segmented bar 8): each column takes the nearest source column of the same phase, so it stays regular
struct hud_zone { int16_t x0, y0, x1, y1; hud_move how; int16_t cap_out = 0, cap_in = 0; uint8_t period = 2; };

// Una versión del programa del i960 (las ROMs que cambian entre versiones; el resto es común). model2a: la placa es
// una Model 2A (el coprocesador es un TGP, MB86234, con sus tablas en COPRO_TABLES, que van en roms; las texturas, la
// luma RAM y la UART donde las tiene la 2A) en lugar de una 2B (un SHARC). map: el mapa del recompilador de esta
// versión (nullptr: i960rec::map_text). coin_ram: arcade_settings::ram_coin en esta versión (0: el de info).
struct program
{
	const char *label; const rom *roms; int n_roms;
	bool model2a = false;
	const char *map = nullptr;
	uint32_t coin_ram = 0;
};

// Una opción de Extras (secretos, trucos): se guarda en settings.ini como `key = n` y el menú la
// recorre por sus valores. El juego la aplica en su frame() (frame_options).
constexpr int MAX_OPTIONS = 16;
struct option
{
	const char *key;            // en settings.ini
	const char *label, *help;   // en el menú (en inglés)
	const char *values[12];     // los nombres de cada valor (0..n-1), hasta un nullptr
	int def = 0;
	int count() const { int n = 0; while (n < 12 && values[n]) n++; return n; }
};

// Cómo guarda el juego los ajustes de su modo test (para Partida gratis y la página del arcade)
enum class arcade_settings {
	none,
	backup_vf2,   // RAM con batería, bloque en 0x3300 con CRC-16 (Virtua Fighter 2, Sonic the Fighters)
	eeprom_s32,   // EEPROM 93C46, bloque "S32Ai!" con su suma (Last Bronx)
	ram_coin,     // un byte de la RAM del juego (coin_ram) es el ajuste de monedas; partida gratis lo pone cada frame
	              // (Dead or Alive: su EEPROM no se toca)
	eeprom_block, // EEPROM 93C46, un bloque de AM3 con cabecera, suma (el CRC por tabla de Last Bronx) y copia: eeprom (Virtual-On)
};

// eeprom_block: dónde está cada cosa (bytes de la EEPROM). La suma es la rutina de AM3 que usa Last Bronx (semilla
// 0xdebdeb00, la tabla de 256 palabras en la ROM del programa), sobre data_len bytes desde data_from; el bloque
// entero se repite en copy. coin_at: COIN/CREDIT SETTING, de 1 (#1) en adelante.
// coin_at2: a second byte the test mode writes the same setting to (Virtual-On's 0x2a; the game reads that one), 0 none
// ram_image: the game's copy of the EEPROM in its work RAM (the same offsets), whose coin bytes free play also writes
// every frame (Virtual-On: 0x502400; it plays by that copy), 0 none
// copy_from: where the block that's repeated at copy starts (Virtual-On 0: the whole of it); coin_add: the coin setting
// as stored (from 1 in AM3's, from 0 in AM1's); free_at: a byte that's 1 with FREE PLAY and 0 otherwise (AM1's), 0:
// none; crc16: the sum is AM1's (Dynamite Cop: CRC-16 0x1021 bit by bit from 0xdebdeb00, 8 more shifts, the high half)
// instead of AM3's (the table's)
struct eeprom_layout {
	const char *head; uint32_t crc_table; int sum_at, data_from, data_len, copy, coin_at, coin_at2 = 0; uint32_t ram_image = 0;
	int copy_from = 0, coin_add = 1, free_at = 0; bool crc16 = false;
};

struct info
{
	// nombres
	const char *id;           // el set de MAME: "sfight"
	const char *title;        // "Sonic the Fighters"
	const char *exe;          // el binario y prefijo de archivos: "sonicfighters"
	const char *zip;          // el zip que se busca en roms/: "sfight.zip"
	// los zips de los otros sets de MAME del juego (Dead or Alive: doab.zip, doaa.zip...): se buscan si no está el
	// suyo, y en ellos las ROMs de la versión elegida en el menú
	const char *const *alt_zips = nullptr; int n_alt_zips = 0;
	const char *pref_name;    // la carpeta de datos del jugador (SDL_GetPrefPath): "Sonic the Fighters Recomp"

	// las ROMs
	uint32_t region_size[N_REGIONS];
	unsigned erase_ff = 1u << TEXTURES;   // las regiones que empiezan a 0xff (MAME ROMREGION_ERASEFF); el resto a 0
	const program *programs; int n_programs;   // la primera completa en el zip; si ninguna, la 0
	const rom *roms; int n_roms;               // las comunes a todas las versiones
	const rom_copy *copies; int n_copies;

	// la placa
	bool geo_mesh = false;    // MAME m_geo_mesh (Last Bronx)
	bool prot_0229 = false;   // protección 317-0229 (Dead or Alive)
	uint32_t prot_5881 = 0;   // el cifrado 315-5881, su clave (Dynamite Cop: 0x2c2a4a93); 0, sin él
	// botones del juego (Punch, Kick, Guard...), los bits 0x01, 0x02, 0x04 de IN1/IN2
	const char *buttons[3];
	// el nombre del botón de guardia en el juego, si no es Guard (Sonic the Fighters: "Barrier"): la pantalla de
	// controles dice "Barrier (Guard)" y "Barrier + Punch"...; nullptr: Guard
	const char *guard_name = nullptr;
	// el tercer botón no es de guardia (Dynamite Cop: Jump): guard_name a secas, sin "(Guard)"
	bool guard_plain = false;
	// doble palanca (Virtual-On): un solo jugador con dos palancas, la izquierda en IN1 y la derecha en IN2 (cada una
	// con disparo 0x01 y turbo 0x02). El mando del jugador 1 las lleva las dos: stick izquierdo o cruceta y stick derecho,
	// LT/RT los disparos y LB/RB los turbos; en el teclado, las teclas del jugador 1 la izquierda y las del 2 la derecha.
	// El mando del jugador 2 hace lo mismo (es el mismo jugador: cualquiera de los dos mandos juega).
	bool twin_stick = false;
	// a credit starts the game at once, without Start (Virtual-On: inserting a coin goes to MACHINE SELECT, FREE PLAY or
	// not): the PC way, Start inserts a coin too
	bool start_coin = false;
	// con partida gratis el juego solo acepta el Start del jugador 1 (Dead or Alive: el 2 pide crédito, en la demo y
	// para retar): a la manera del PC, el Start del jugador 2 quita la partida gratis unos frames, mete una moneda del
	// jugador 2 y pulsa su Start (model2a::pause_free_play; solo arcade_settings::ram_coin)
	bool start2_credit = false;
	// pantalla ancha: un viewport de al menos este ancho (de 496) se ensancha (Hor+)
	int wide_min_width = 490;
	arcade_settings settings = arcade_settings::none;
	int free_play_coin = 26;          // el ajuste de monedas (desde 0) que es FREE PLAY (VF2: 25; Last Bronx: 26, #27)
	uint8_t assign_end = 0x5d;
	eeprom_layout eeprom{};           // eeprom_block: su formato
	// eeprom_block: el juego trabaja con una copia de esos ajustes en la RAM con batería, con su propio bloque (la misma
	// suma; Virtual-On: "SEGA.AM#3.VRON.", la suma en 0x14 de 0x16-0x37, el ajuste en 0x2a y 0x30, el bloque repetido
	// en 0x20c), y es la que lee al arrancar mientras esté bien: el ajuste se escribe en las dos (head nullptr: ninguna)
	eeprom_layout backup_block{};
	uint32_t coin_ram = 0;            // ram_coin: la dirección del byte        // backup_vf2: el bloque GAME ASSIGNMENT va de 0x3340 a 0x3300 + esto (VF2 0x5d)

	// Extras: sus opciones y lo que hacen. frame() se llama al empezar cada frame de la placa (antes
	// de que corra el i960), con el valor de cada opción; escribe en la RAM con model2a::poke*.
	const option *options = nullptr; int n_options = 0;
	const char *extras_help = nullptr;   // la ayuda de Extras en el menú principal (en inglés; nullptr: la genérica)
	bool has_intro = false;              // un vídeo de introducción del jugador (assets/video/intro.mpg)
	bool intro_caption = false;          // su "START TO SKIP" con la letra del HUD del juego (intro::game_text: Last Bronx)
	void (*frame)(model2a &m, const int *values) = nullptr;
	// lo mismo al acabar el frame (lo que tiene que ir después de que el juego lea las entradas)
	void (*frame_after)(model2a &m, const int *values) = nullptr;
	// Pantalla ancha: si las capas de tiles del fondo siguen a los lados en este frame (repitiendo su mapa, bien
	// para el panorama de un combate, mal para una pantalla fija como la selección). nullptr: siempre que el frame
	// sea ancho.
	bool (*wide_2d)(model2a &m) = nullptr;
	bool wide_mirror = false;
	// Display > Stage, the training room (model2_video::room_classify): checked in this game (the stage told from the
	// fighters by the engine's rule: Last Bronx, Dead or Alive, Fighting Vipers, Sonic the Fighters)
	bool training_room = false;
	// the training room only while this says the game is in a fight (nullptr: whenever the engine's rule finds one;
	// Sonic the Fighters' ranking and story scenes have fighters on a stage too)
	bool (*in_fight)(model2a &m) = nullptr;
	// las piezas del HUD que van a los bordes en un combate ancho (Display > HUD at the edges), cuando wide_2d dice que
	// hay escenario
	const hud_zone *hud_zones = nullptr; int n_hud_zones = 0;
	// Display > Translucent trails: the textures (their place in texture memory, texx/texy as the geometrizer sets
	// them) of the game's weapon trails, drawn blended at half over what's behind them instead of opaque (Last Bronx)
	struct texture_at { uint16_t x, y; };
	const texture_at *trail_textures = nullptr; int n_trail_textures = 0;   // pantalla ancha: los lados del fondo en espejo desde el borde (sin panorama: el mapa daba un corte)
	// Arreglos de la RAM con batería guardada al cargarla (p. ej. lo que estropeó una versión anterior); true si cambió
	bool (*fix_backup)(uint8_t *backup, size_t size) = nullptr;
};

const info &get();

} // namespace game
