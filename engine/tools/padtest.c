// Prueba de mandos: lista los mandos que ve SDL3 (nombre, vid:pid, tipo, mapping) y muestra durante 90 s
// los botones y ejes del primero. cc engine/tools/padtest.c $(pkg-config --cflags --libs sdl3) -o build/padtest
#include <SDL3/SDL.h>
#include <stdio.h>
int main(void) {
	SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
	if (!SDL_Init(SDL_INIT_GAMEPAD)) { printf("init: %s\n", SDL_GetError()); return 1; }
	int n = 0; SDL_JoystickID *ids = SDL_GetGamepads(&n);
	printf("gamepads: %d\n", n);
	SDL_Gamepad *g = NULL;
	for (int i = 0; i < n; i++) {
		printf("  %s  %04x:%04x type %d\n  mapping: %s\n", SDL_GetGamepadNameForID(ids[i]), SDL_GetGamepadVendorForID(ids[i]), SDL_GetGamepadProductForID(ids[i]), SDL_GetGamepadTypeForID(ids[i]), SDL_GetGamepadMappingForID(ids[i]));
		if (!g) g = SDL_OpenGamepad(ids[i]);
	}
	if (!g) return 0;
	printf("pulsa botones durante 15 s (Select sobre todo)...\n"); fflush(stdout);
	Uint64 end = SDL_GetTicks() + 90000; SDL_Event e;
	while (SDL_GetTicks() < end) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) { printf("down %s\n", SDL_GetGamepadStringForButton(e.gbutton.button)); fflush(stdout); }
			if (e.type == SDL_EVENT_JOYSTICK_BUTTON_DOWN) { printf("  (raw joystick button %d)\n", e.jbutton.button); fflush(stdout); }
		}
		SDL_Delay(5);
	}
	return 0;
}
