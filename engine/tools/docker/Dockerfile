# Imagen de compilación de los paquetes de Linux y de la Steam Deck (ports.m2): el SDK del Steam
# Runtime 3 «sniper» de Valve (glibc 2.31: lo que trae cualquier Steam, también SteamOS) con SDL3
# (compartida, va en el paquete) y FreeType (estática) ya compiladas en /opt/m2deps, comprobadas
# con su SHA-256. La construye tools/release/container.sh como localhost/m2-build:sniper
# (podman o docker), como hace ~/Projects/losgatos.network/ports/steamdeck con su tools/docker/.
FROM registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest

ARG SDL_VERSION=3.4.18
ARG SDL_SHA256=9c75cf16330322c217dedd2e0609f1124f1b54b8633e763467b4684d0f4334a3
ARG FT_VERSION=2.14.3
ARG FT_SHA256=36bc4f1cc413335368ee656c42afca65c5a3987e8768cc28cf11ba775e785a5f
ENV CC=gcc-14 CXX=g++-14 M2_DEPS=/opt/m2deps

RUN set -eux; mkdir -p /tmp/b && cd /tmp/b; \
    curl -fsSL -o SDL3.tar.gz https://github.com/libsdl-org/SDL/releases/download/release-${SDL_VERSION}/SDL3-${SDL_VERSION}.tar.gz; \
    echo "${SDL_SHA256}  SDL3.tar.gz" | sha256sum -c -; \
    tar xzf SDL3.tar.gz; \
    cmake -S SDL3-${SDL_VERSION} -B sdl -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=${M2_DEPS} \
        -DCMAKE_INSTALL_LIBDIR=lib -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_STATIC=OFF; \
    cmake --build sdl && cmake --install sdl; \
    curl -fsSL -o freetype.tar.xz https://downloads.sourceforge.net/project/freetype/freetype2/${FT_VERSION}/freetype-${FT_VERSION}.tar.xz; \
    echo "${FT_SHA256}  freetype.tar.xz" | sha256sum -c -; \
    tar xJf freetype.tar.xz; \
    cmake -S freetype-${FT_VERSION} -B ft -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=${M2_DEPS} \
        -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DBUILD_SHARED_LIBS=OFF -DFT_DISABLE_ZLIB=ON \
        -DFT_DISABLE_BZIP2=ON -DFT_DISABLE_PNG=ON -DFT_DISABLE_HARFBUZZ=ON -DFT_DISABLE_BROTLI=ON; \
    cmake --build ft && cmake --install ft; \
    cd / && rm -rf /tmp/b

CMD ["bash"]
