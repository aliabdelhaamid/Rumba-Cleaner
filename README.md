# Simulador de Rumba

Este proyecto implementa el comportamiento de una Rumba simulada sobre un mapa cargado desde un archivo `.pgm`. El robot arranca desde su base, recorre el entorno, evita obstáculos, limpia suciedad y vuelve a recargarse cuando la batería baja de un umbral mínimo.

La lógica principal está en [rumba.c](rumba.c) y usa la API declarada en [simula.h](simula.h) y proporcionada por [simula.o](simula.o).

## Requisitos

- Un sistema Linux o una máquina virtual Linux.
- Un compilador C compatible con `simula.o`.
- La biblioteca matemática al enlazar (`-lm`).

> `simula.o` es un objeto ELF, por eso este proyecto no está pensado para compilarse directamente en macOS ni en Windows.

## Compilación

Desde la carpeta del proyecto:

```bash
gcc rumba.c simula.o -lm -o rumba
```

## Ejecución

El programa acepta opcionalmente un mapa en formato PGM:

```bash
./rumba map.pgm
```

Si no se indica mapa, el simulador se ejecuta con la configuración por defecto disponible en la biblioteca.

Durante la ejecución:

- pulsa `s` para activar el robot al inicio;
- el robot avanza, gira al detectar choques y limpia mientras encuentre suciedad;
- cuando la batería baja, vuelve a la base y se recarga;
- al finalizar, pulsa `e` para mostrar la visualización de la simulación.

## Comportamiento

El ciclo principal del robot está pensado para ser simple y robusto:

- avanza una casilla en cada iteración;
- usa el bumper para reaccionar ante obstáculos;
- limpia automáticamente si el sensor infrarrojo detecta suciedad;
- regresa a la base cuando la batería cae por debajo de un umbral;
- termina mostrando el mapa final de la simulación.

## Archivos del proyecto

- [rumba.c](rumba.c): comportamiento del robot.
- [simula.h](simula.h): interfaz del simulador.
- [simula.o](simula.o): biblioteca binaria del simulador.
- [map.pgm](map.pgm): mapa de ejemplo.

## Notas

- El tiempo de simulación configurado en el código es de 2500 unidades.
- El comportamiento actual prioriza explorar, limpiar y volver a base cuando falta batería.


<img src="mapa_ejemplo.png" alt="Mapa de ejemplo" width="500" />