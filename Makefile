# ports.m2 por sí solo compila el juego de ejemplo (Last Bronx, games/lastbronx) para probar el motor.
# Los juegos de verdad tienen su propio repo con ports.m2 como submódulo (ver docs/engine.md).
M2 := .
include games/lastbronx/game.mk
include engine.mk
