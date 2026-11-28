# Objetivo

Con el trabajo que hemos hecho en /home/pandi/Projects/ports.lastbronx (lee su memoria)

Quiero hacer lo mismo para 3 juegos más de Model 2, incluido desactivar secretos desde el menú, mapear botones del mando, estirar la pantalla hasta 16:9... Debemos generar releases para linux y en especial para SteamDeck, incluyendo un script de instalación que añada el juego en Steam junto con las imagenes de SteamGridDB. Como no vamos a incluir las imagenes en el repo, el script se descargará las imagenes adecuadas para usarlas. También quiero poder incluir el juego en Steam en mi Fedora (no sé si el script de incluir en steam es universal)

Toda la memoria debe vivir en /home/pandi/Projects/ports.m2 así como las herramientas compartidas entre todos los ports. Crea scripts para instalar todas las dependencias que necesites. Al igual que hacemos en /home/pandi/Projects/steamdeck.ports usa un dockerfile para compilar el build de SteamDeck. Todas estas herramientas, etc, que están en el directorio ports.m2, súbelas a git@github.com:jlcampana/ports.m2.git

La documentación para los repos, hazla en inglés.

## Ports de juegos

### Sonic the Fighters

Roms: /run/media/pandi/Roms/isos.ports/model2
Ficheros de roms: sfight.zip
Directorio del proyecto: /home/pandi/Projects/ports.sonicfighters
Repositorio de Github: git@github.com:jlcampana/ports.sonicfighters.git
SteamGridDB: https://www.steamgriddb.com/game/29859

### Fighting Vipers

Roms: /run/media/pandi/Roms/isos.ports/model2
Ficheros de roms: fvipers*.zip
Directorio del proyecto: /home/pandi/Projects/ports.fightingvipers
Repositorio de Github: git@github.com:jlcampana/ports.fvipers.git
SteamGridDB: https://www.steamgriddb.com/game/34896

### Dead or Alive

Roms: /run/media/pandi/Roms/isos.ports/model2
Ficheros de roms: doa*.zip
Directorio del proyecto: /home/pandi/Projects/ports.doa
Repositorio de Github: git@github.com:jlcampana/ports.doa.git
SteamGridDB: https://www.steamgriddb.com/game/37548