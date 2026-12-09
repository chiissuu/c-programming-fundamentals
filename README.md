# Fundamentos de programación en C

[![CI](https://github.com/chiissuu/c-programming-fundamentals/actions/workflows/ci.yml/badge.svg)](https://github.com/chiissuu/c-programming-fundamentals/actions/workflows/ci.yml) [![Licencia: MIT](https://img.shields.io/badge/licencia-MIT-green)](LICENSE)

Prácticas y ejercicios evaluables de **Introducción a la Programación I y II** de 1º de Ingeniería del Software en la U-TAD (curso 2024-2025). Van desde lo básico (variables, condicionales, bucles) hasta memoria dinámica, estructuras de datos y lectura y escritura de ficheros.

Todos los programas se escribieron y compilaron con **gcc en Cygwin**.

## Contenido

| Carpeta | Asignatura | Temas principales |
| --- | --- | --- |
| [`ipr1/practica-1/`](ipr1/practica-1) | Programación I | Entrada/salida, condicionales, operadores lógicos y de bits |
| [`ipr1/practica-2/`](ipr1/practica-2) | Programación I | Bucles, funciones, números aleatorios, recursividad |
| [`ipr1/practica-3/`](ipr1/practica-3) | Programación I | Arrays, cadenas, matrices, colas |
| [`ipr2/evaluable-1/`](ipr2/evaluable-1) | Programación II | Argumentos de `main` (`argc`/`argv`), `struct`, `enum` |
| [`ipr2/evaluable-2/`](ipr2/evaluable-2) | Programación II | Memoria dinámica con `malloc` y `realloc` |
| [`ipr2/evaluable-3/`](ipr2/evaluable-3) | Programación II | Ficheros de texto y lectura dinámica de líneas |

## Programación I

### Práctica 1 · Condicionales y operadores

| Programa | Qué hace |
| --- | --- |
| `a-clave-tres-caracteres-facil.c` | Valida una clave de tres caracteres (mayúscula, minúscula y número) con `if`. |
| `a-clave-tres-caracteres-dificil.c` | La misma validación leyendo la clave carácter a carácter con bucles. |
| `b-calificaciones.c` | Pide las notas de las pruebas, del examen final y la asistencia, y dice si se aprueba la asignatura. |
| `c-entero-tres-cifras.c` | Descompone un número de tres cifras en centenas, decenas y unidades. |
| `d-operaciones-logicas.c` | Evalúa proposiciones aritméticas, lógicas y relacionales sobre dos enteros. |
| `e-descomposicion-bits.c` | Divide un entero de 32 bits en sus cuatro bytes con desplazamientos y máscaras. |

### Práctica 2 · Bucles, funciones y recursividad

| Programa | Qué hace |
| --- | --- |
| `a-tablas-multiplicar.c` | Juego para practicar las tablas con preguntas aleatorias, vidas y puntuación. |
| `b-incremento-hasta-100.c` | Juego de llegar exactamente a 100 en un número limitado de operaciones. |
| `c-potencia.c` | Calculadora de potencias que valida el exponente. |
| `d-suma-digitos-impares.c` | Suma de forma **recursiva** los dígitos impares de un número. |

### Práctica 3 · Arrays y cadenas

| Programa | Qué hace |
| --- | --- |
| `a-lista-nombres.c` | Lista de nombres en una matriz de caracteres: añadir, mostrar y detectar repetidos. |
| `b-colas.c` | Cola implementada sobre un array: encolar, desencolar e inspeccionar. |
| `c-tres-en-raya.c` | Tres en raya para dos jugadores sobre una matriz 3×3. |

## Programación II

### Evaluable 1 · Argumentos, estructuras y enumeraciones

| Programa | Qué hace |
| --- | --- |
| `1-contador-caracteres.c` | Recibe tres caracteres por línea de comandos y cuenta cuántas veces aparecen en un texto. |
| `2-sorteo.c` | Sortea ganadores entre los jugadores pasados como argumentos. |
| `3-lista-objetos.c` | Lee objetos con formato `id:peso:categoría` y los guarda en `struct` con `enum`. |
| `4-lista-compra.c` | Lista de la compra con menú para listar, introducir y eliminar productos. |
| `5-partidos-ping-pong.c` | Registra jugadores y genera el horario de un torneo de ping pong. |

### Evaluable 2 · Memoria dinámica

| Programa | Qué hace |
| --- | --- |
| `1-adivinar-numero.c` | Adivinar un número del 1 al 1000 guardando los intentos en un array dinámico. |
| `2-clasificar.c` | Cuenta la frecuencia de los caracteres recibidos con una lista que crece con `realloc`. |
| `3-autopista.c` | Simulación de vehículos en una autopista: crear vehículos y actualizar posiciones. |
| `4-cola-dinamica.c` | Cola de clientes con memoria dinámica. |

### Evaluable 3 · Ficheros

| Programa | Qué hace |
| --- | --- |
| `1-gestion-alumnos.c` | Gestión de alumnos guardada en `alumnos.txt`: listar, añadir, guardar y buscar. |
| `2-analisis-fichero.c` | Busca palabras en un fichero y genera un `.out` con sus apariciones y líneas. |
| `3-estrechar-texto.c` | Reescribe un texto con un ancho máximo de línea y corta las palabras con guion. |

En estos ejercicios no usé `string.h` (pensaba que no estaba permitido), así que las funciones de cadenas, como la comparación, están hechas a mano.

> **Correcciones posteriores.** Tal como se entregaron, los tres programas del Evaluable 3 no compilaban o no terminaban de funcionar. Los he corregido con cambios mínimos, sin tocar la lógica. Cada archivo explica al principio qué se cambió y por qué.

#### Ejemplos de uso

```bash
cd ipr2/evaluable-3

gcc 2-analisis-fichero.c -o analisis
./analisis buscar.txt que mas distintas
# buscar.out:
# que. Numero de ocurrencias: 4. Lineas: 1 1 3 5
# mas. Numero de ocurrencias: 2. Lineas: 1 3
# distintas. Numero de ocurrencias: 2. Lineas: 2 4

gcc 3-estrechar-texto.c -o estrechar
./estrechar quijote.txt quijote_salida.txt 20
```

## Compilar

Cada archivo es un programa independiente:

```bash
gcc -Wall -std=gnu11 ruta/al/programa.c -o programa
./programa
```

## Licencia

Distribuido bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE).

## Autor

**Jesús León Romero Atienza**: [github.com/chiissuu](https://github.com/chiissuu)
