

/*###############################################
# Programa: Ejercicio2: Sorteo					#
# Autor: Jesús León Romero Atienza              #
# Fecha: 01/03/2025                             #
###############################################*/


// ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h>
	#include <stdlib.h> // Librerias para pasar cadenas a números.
	#include <time.h> // Libreria para el funcionamiento del getrand.

	// 1.2 Definiciones
	#define MAX_TAM 10 // Un máximo de 10 jugadores.


// ###### 2. Prototipos de funciones: ######

	// 2.1 Definición de funciones
	int esNombreValido(char *nombre);


// ###### 3. Programa principal (función principal main): ######

int main(int argc, char *argv[]) {
	
	// 3.1 Si en la barra de comando no se han introducido más de 2 argumentos, salta un mensaje de error dando directrices del programa al usuario,
	 if (argc < 2) {
        printf("ERROR: Se debe introducir al menos un jugador: <%s> <jugador> ... \n", argv[0]);
        return 1;
    }
	
	// 3.2 Se verifica si el el primer argumento de la barra de comandos es un número.
    int numGanadores = 1; // Variable para almacenar el numero de ganadores que se han pasado por consola.
    int inicioJugadores = 1; // Variable que almacena cual es el incio donde se empieza el conteo de los jugadores.

    if (argv[1][0] >= '0' && argv[1][0] <= '9') {
        numGanadores = atoi(argv[1]); //El 'atoi' es una función del stdlib que transforma la cadena del argv a número.
        inicioJugadores = 2;
    }

	// 3.3 Se verifica que el número de jugadores sea correcto.
    int totalJugadores = argc - inicioJugadores; // El número total de jugadores serán todos los argumentos quitandole el número 'si hay' y el nombre del programa.
    
    if (totalJugadores < 1 || totalJugadores > MAX_TAM) {
        printf("\nERROR: El numero de jugadores es invalido: debe ser entre 1 y %d.\n", MAX_TAM);
        return 1;
    }
    
	// 3.4 Se hace un bucle for que recorre desde el incio de los nombres que no contengan ningún numero ni guión desde su función correspondiente.
    for (int i = inicioJugadores; i < argc; i++) {
        if (esNombreValido(argv[i]) == 0) {
            printf("\nERROR: Por lo tanto, tus nombres no son validos.\n");
            return 1;
        }
    }
    
	// 3.5 Pasamos a la verificación que se encarga de que el numero de ganadores no pueda ser mayor al número de jugadores,
    if (numGanadores > totalJugadores) {
        printf("\nERROR: No puede haber mas ganadores que jugadores.\n");
        return 1;
    }
    
    // 3.6 Finalmente, se genera la semilla de números aleatorios y se imprimen los ganadores.
    srand(time(NULL));
    int indiceInicio = rand() % totalJugadores; // Número aleatorio entre los jugadores.
    
	if (numGanadores == 1){
		printf("\nEl ganador es: %s.", argv[indiceInicio]);		
	} else {
		printf("\nLos ganadores son: ");
		for (int i = 0; i < numGanadores; i++) {
			printf("%s", argv[inicioJugadores + (indiceInicio + i) % totalJugadores]);
			if (i < numGanadores - 1) {
				printf(", ");
			}
		}
		printf(".\n");	
	}
	
    return 0;
}

// ###### 4. Codificación de funciones propias: ######

	// 4.1 Función que verifica que los nombres introducidos no tengan ningún número ni guiones.
	int esNombreValido(char *nombre) {
		if (nombre[0] >= '0' && nombre[0] <= '9') {
			printf("\nUn nombre contiene un numero.\n");
			return 0; 
		}
		for (int i = 0; nombre[i] != '\0'; i++) {
			if (nombre[i] == '-') {
				printf("\nUn nombre contiene guion");
				return 0; 
			}
		}
    return 1;
}