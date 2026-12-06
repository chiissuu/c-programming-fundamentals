/* Enunciado:
Implementa un juego de Tic Tac Toe para jugar en la terminal. Para implementar el tablero de 3 por 3
celdas (9 en total) hay que emplear un array bidimensional. El juego debe permitir que dos jugadores se
turnen para ingresar sus marcas (“X” o “O”) y determinar el ganador o si hay un empate. Se considera
empate cuando un jugador no puede introducir nuevas marcas y se considera victoria de un jugador
cuando este cumple 3 marcas seguidas formando una línea vertical, horizontal o diagonal. Este ejercicio
permite desarrollar la capacidad de resolver problemas con arrays con más de una dimensión.
Los prototipos de funciones a implementar:
void inicializarTablero(char tablero[3][3]);
void imprimirTablero(char tablero [3][3]);
int comprobarVictoria(char tablero [3][3]);
void hacerMovimiento(char tablero [3][3], int jugador);
*/






/*Programa: Ejercicio C. Tic Tac Toe
Autor: Jesús León Romero Atienza
Fecha: 16/12/2024
*/






// Directivas de procesador:

	// Liberarias
	#include <stdio.h>


	// Prototipos de funciones
	void inicializarTablero(char tablero[3][3]);
	void imprimirTablero(char tablero[3][3]);
	int comprobarVictoria(char tablero[3][3]);
	void hacerMovimiento(char tablero[3][3], int jugador);



// Función principal main:
int main() {
    // Directivas globales:
    char tablero[3][3];  // Declara el tablero 3x3.
    int jugador = 1;     // Jugador 1 es el que inicia el juego.
    int movimientos = 0; // Contador de movimientos realizados.
    int victoria = 0;    // Indicador de victoria.

    // Programa:
    inicializarTablero(tablero);

    printf("\nTic Tac Toe\n");

    while (movimientos < 9 && victoria == 0) {
        imprimirTablero(tablero);
        hacerMovimiento(tablero, jugador);

        movimientos++;
        victoria = comprobarVictoria(tablero);

        if (victoria == 0) {
            // Se cambia de jugador de una forma en la que si esta jugando el 2 se va a restar a 3 quedando uno y este sera el jugador siguiente y vicerversa.
            jugador = 3 - jugador;  
        }
    }

    imprimirTablero(tablero);

    if (victoria == 1) {
        printf("Jugador %d gana\n", jugador);
    } else {
        printf("Es un empate.\n");
    }

    return 0;
}



//Desarollo de funciones:


	// Función que crea los espacios vacios que va a tener el juego siendo estos 3x3 como ne el TTT.
	void inicializarTablero(char tablero[3][3]) {
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				tablero[i][j] = ' ';
			}
		}
	}

	// Función que va a imprimir el tablero de una forma visual.
	void imprimirTablero(char tablero[3][3]) {
		printf("\n");
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				printf(" %c ", tablero[i][j]);
				if (j < 2) printf("|");
			}
			printf("\n");
			if (i < 2) printf("---|---|---\n");
		}
		printf("\n");
	}

	// FUNCION DE COMPROBACION DE VICTORIA:
	int comprobarVictoria(char tablero[3][3]) {
		// Revisar filas, si se han conectado 3.
		for (int i = 0; i < 3; i++) {
			if (tablero[i][0] != ' ' && tablero[i][0] == tablero[i][1] && tablero[i][1] == tablero[i][2]) {
				return 1; // Devuelve 1 para que  victoria sea 1.
			}
		}

		// Revisar columnas, si se han conectado 3.
		for (int j = 0; j < 3; j++) {
			if (tablero[0][j] != ' ' && tablero[0][j] == tablero[1][j] && tablero[1][j] == tablero[2][j]) {
				return 1; // Devuelve 1 para que  victoria sea 1.
			}
		}

		// Revisar diagonales, si se han conectado 3.
		if (tablero[0][0] != ' ' && tablero[0][0] == tablero[1][1] && tablero[1][1] == tablero[2][2]) {
			return 1; // Devuelve 1 para que  victoria sea 1.
		}
		if (tablero[0][2] != ' ' && tablero[0][2] == tablero[1][1] && tablero[1][1] == tablero[2][0]) {
			return 1; // Devuelve 1 para que  victoria sea 1.
		}

		// Si no hay victoria, devuelve 0 a victoria.
		return 0;
	}



	// FUNCION DE FUNCIONAMIENTO DE LOS MOVIMIENTOS:
	void hacerMovimiento(char tablero[3][3], int jugador) {
		int fila, columna;
		char marca;

		// Asignar la marca según el jugador.
		if (jugador == 1) {
			marca = 'X';
		} else {
			marca = 'O';
		}

		int movimientoValido = 0; // Variable para controlar la validez del movimiento.

		// Se pedirá el movimiento hasta que sea correcto.
		while (movimientoValido == 0) {
			printf("Jugador %d, introduce tu movimiento (fila y columna): ", jugador);
			scanf("%d %d", &fila, &columna);

			// Verificar que la posición sea válida.
			if (fila >= 0 && fila < 3 && columna >= 0 && columna < 3 && tablero[fila][columna] == ' ') {
				tablero[fila][columna] = marca;
				movimientoValido = 1; // Como el movimiento el valido, se sale del bucle.
			} else {
				printf("Movimiento no valido. Intentalo de nuevo.\n"); // Si la posición del movimiento no existe en la tabla o esta repetido, salta un mensaje de error,
			}
		}
	}