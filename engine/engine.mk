# ports.m2: el motor Model 2 (i960 recompilado, SHARC, geometrizador, render, sonido, host SDL3).
# Lo incluye el Makefile de cada juego, que antes define:
#   M2        dónde está el motor (games/<juego>: ../../engine)
#   GAME_TAG  el prefijo de los tags de sus versiones (sonicfighters: sonicfighters-v0.3.0)
#   GAME_EXE  el nombre del binario (sonicfighters)
#   GAME_DATA_SRC  los .cpp de datos del juego: su game::get() y su mapa (i960rec::map_text)
#   GAME_SRC       el resto: sus ganchos en la máquina y en el menú (game_hooks.h)
# y luego: make -j$(nproc)  ->  build/bin/$(GAME_EXE) y las herramientas (m2run, m2dis, sharcdis).
# Compilar con TMPDIR en disco si /tmp es pequeño (m68000-sd*.cpp generan .s enormes).
# Nada de la ROM se versiona: todo lo derivado va a build/.

M2 ?= .
CXX ?= clang++
CXXFLAGS ?= -std=c++20 -O2 -g -Wall -Wno-unused-variable -Wno-unused-but-set-variable -Wno-unused-function
CXXFLAGS += -I$(M2)/src/core/shim_include -I$(M2)/src $(EXTRA_CFLAGS)
LDLIBS ?= -lz
SDL_CFLAGS ?= $(shell pkg-config --cflags sdl3 2>/dev/null)
SDL_LIBS ?= $(shell pkg-config --libs sdl3 2>/dev/null)
FT_CFLAGS ?= $(shell pkg-config --cflags freetype2 2>/dev/null)
FT_LIBS ?= $(shell pkg-config --libs freetype2 2>/dev/null)

OBJ ?= build/obj
BIN ?= build/bin
# los objetos: los del motor en $(OBJ)/m2/ (rutas relativas a $(M2)), los del juego en $(OBJ)/game/
m2o = $(addprefix $(OBJ)/m2/,$(patsubst %.cpp,%.o,$(1)))
gameo = $(addprefix $(OBJ)/game/,$(patsubst %.cpp,%.o,$(1)))

all: $(BIN)/$(GAME_EXE) $(BIN)/m2run m2tools

# la versión, la fecha y el commit del menú (de git; las builds sin git los reciben en el entorno)
# (monorepo: los tags de cada juego llevan su prefijo, GAME_TAG-v0.3.0; la versión, sin él)
ifneq ($(GAME_TAG),)
VF2_VERSION ?= $(shell git describe --tags --always --match '$(GAME_TAG)-v*' 2>/dev/null | sed 's/^$(GAME_TAG)-//' || echo dev)
else
VF2_VERSION ?= $(shell git describe --tags --always 2>/dev/null || echo dev)
endif
VF2_DATE ?= $(shell git log -1 --format=%cd --date=format:'%b %-d %Y' 2>/dev/null)
VF2_COMMIT ?= $(shell git rev-parse --short HEAD 2>/dev/null)
VF_LOBBY_URL :=
$(OBJ)/version.h: FORCE
	@mkdir -p $(OBJ)
	@printf '#define VF2_VERSION "%s"\n#define VF2_DATE "%s"\n#define VF2_COMMIT "%s"\n#define VF_LOBBY_URL "%s"\n' "$(VF2_VERSION)" "$(VF2_DATE)" "$(VF2_COMMIT)" "$(VF_LOBBY_URL)" > $@.tmp
	@cmp -s $@.tmp $@ && rm -f $@.tmp || mv $@.tmp $@
FORCE:

$(OBJ)/m2/%.o: $(M2)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@
$(OBJ)/game/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# ---- las piezas del motor (rutas relativas a $(M2)) ----
SHARC = src/core/sharc.cpp third_party/mame/sharc/sharcops_table.cpp third_party/mame/sharc/sharc_dasm.cpp
CORE = third_party/mame/i960/i960.cpp third_party/mame/i960/i960dis.cpp src/core/mame_shim.cpp $(SHARC) src/core/mb86233.cpp \
	src/core/i960_device.cpp src/rec/i960_rec.cpp src/rec/i960_analyse.cpp src/rec/i960_native.cpp
MACHINE = src/machine/model2a.cpp src/machine/prot0229.cpp src/machine/prot5881.cpp src/machine/random_fighter.cpp src/machine/hud_names.cpp \
	src/machine/model2_video.cpp src/machine/model2_smooth.cpp src/machine/scsp.cpp src/machine/scspdsp.cpp
M68000 = third_party/mame/m68000/m68000.cpp third_party/mame/m68000/m68000-decode.cpp \
	third_party/mame/m68000/m68000-sdf.cpp third_party/mame/m68000/m68000-sdp.cpp
HOST = src/host/romset.cpp src/host/input_script.cpp
NET_SRC = src/net/session.cpp src/net/link.cpp src/net/room_link.cpp src/net/stun.cpp src/net/http.cpp src/net/watch.cpp
GEN_NONE = src/rec/gen_none.cpp
GAME_DATA_OBJ = $(call gameo,$(GAME_DATA_SRC))
GAME_OBJ = $(call gameo,$(GAME_SRC)) $(GAME_DATA_OBJ)
ENGINE_OBJ = $(call m2o,$(MACHINE) $(HOST) $(CORE) $(M68000))

# SLJIT (BSD-2), C compilado con el driver de C++
SLJIT_OBJ = $(OBJ)/m2/third_party/sljit/sljitLir.o
$(SLJIT_OBJ): $(M2)/third_party/sljit/sljitLir.c
	@mkdir -p $(dir $@)
	$(CXX) -x c -O2 -w -DSLJIT_CONFIG_AUTO=1 -c $< -o $@

# el render: RENDER_FLAGS (ver docs/vf2: FMA); la aritmética del juego, sin fusionar a*b+c
$(OBJ)/m2/src/machine/model2_video.o $(OBJ)/m2/src/machine/model2_smooth.o: CXXFLAGS += $(RENDER_FLAGS)
GAME_FLAGS = -ffp-contract=off
$(call m2o,$(CORE) src/machine/model2a.cpp src/machine/random_fighter.cpp): CXXFLAGS += $(GAME_FLAGS)
$(OBJ)/m2/src/core/sharc.o $(OBJ)/m2/third_party/mame/sharc/sharcops_table.o: CXXFLAGS += -I$(M2)/src/core

# RmlUi (MIT): el menú
RML_SRC = $(patsubst $(M2)/%,%,$(wildcard $(M2)/third_party/rmlui/Source/Core/*.cpp $(M2)/third_party/rmlui/Source/Core/*/*.cpp)) \
	third_party/rmlui/Backends/RmlUi_Platform_SDL.cpp third_party/rmlui/Backends/RmlUi_Renderer_SDL.cpp
RML_CFLAGS = -DRMLUI_STATIC_LIB -DRMLUI_FONT_ENGINE_FREETYPE -DRMLUI_SDL_VERSION_MAJOR=3 -I$(M2)/third_party/rmlui/Include -I$(M2)/third_party/rmlui/Backends
$(OBJ)/m2/third_party/rmlui/%.o: CXXFLAGS += $(RML_CFLAGS) $(FT_CFLAGS) $(SDL_CFLAGS) -w
HOST_UI = src/host/main.cpp src/host/intro.cpp src/host/menu.cpp src/host/online.cpp src/host/i18n.cpp src/host/text.cpp \
	src/host/links.cpp src/host/vf2_netplay.cpp src/host/sysinfo.cpp src/host/d3d11_map.cpp src/host/stb_image_impl.cpp
$(call m2o,$(HOST_UI)): CXXFLAGS += $(SDL_CFLAGS) $(RML_CFLAGS)
$(GAME_OBJ): CXXFLAGS += $(SDL_CFLAGS) $(RML_CFLAGS)
$(OBJ)/m2/src/host/main.o $(OBJ)/m2/src/host/online.o: $(OBJ)/version.h
$(OBJ)/m2/src/host/main.o $(OBJ)/m2/src/host/online.o: CXXFLAGS += -I$(OBJ)
# (los assets del motor para las builds de desarrollo: menú y fuentes; los paquetes los llevan al lado)
$(OBJ)/m2/src/host/main.o: CXXFLAGS += -DM2_ASSETS='"$(abspath $(M2))/assets"'
$(OBJ)/m2/src/host/stb_image_impl.o: CXXFLAGS += -w

# el 3D en la GPU: SDL_GPU (Vulkan en Linux); GPU3D=none, solo el de la CPU
GPU3D ?= sdlgpu
ifeq ($(GPU3D),sdlgpu)
GPU3D_OBJ = $(OBJ)/m2/src/gpu/gpu3d_sdlgpu.o
$(OBJ)/m2/src/gpu/gpu3d_sdlgpu.o: CXXFLAGS += $(SDL_CFLAGS)
$(OBJ)/m2/src/host/main.o: CXXFLAGS += -DVF2_GPU3D_SDL=1
endif

# ---- el juego ----
$(BIN)/$(GAME_EXE): $(call m2o,$(HOST_UI) $(NET_SRC) $(GEN_NONE) $(RML_SRC)) $(ENGINE_OBJ) $(GAME_OBJ) $(SLJIT_OBJ) $(GPU3D_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS) $(SDL_LIBS) $(FT_LIBS)

# ---- herramientas (headless) ----
# m2run: N frames sin ventana, capturas, volcados, guiones de entradas, cobertura (vf2run de vf2-recomp)
$(BIN)/m2run: $(call m2o,tools/vf2run.cpp src/host/stb_image_impl.cpp $(GEN_NONE)) $(ENGINE_OBJ) $(GAME_OBJ) $(SLJIT_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)
# m2dis: desensamblador y análisis estático del i960 (el mapa del recompilador)
$(BIN)/m2dis: $(call m2o,tools/lbdis.cpp src/core/mame_shim.cpp third_party/mame/i960/i960dis.cpp src/rec/i960_analyse.cpp) $(GAME_DATA_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)
# m2romset: las regiones de ROM del zip del jugador a build/rom/*.bin
$(BIN)/m2romset: $(call m2o,tools/vf2romset.cpp $(HOST)) $(GAME_DATA_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)
$(BIN)/sharcdis: $(call m2o,tools/sharcdis.cpp third_party/mame/sharc/sharc_dasm.cpp src/core/mame_shim.cpp)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)
m2tools: $(BIN)/m2dis $(BIN)/m2romset $(BIN)/sharcdis
.PHONY: all m2tools

clean:
	rm -rf $(OBJ) $(BIN)
.PHONY: clean FORCE
-include $(shell find $(OBJ) -name '*.d' 2>/dev/null)
