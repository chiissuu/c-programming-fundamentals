

/*###############################################
# Programa: Ejercicio1Práctica2 adivinarNumero	#
# Autor: Jesús León Romero Atienza              #
# Fecha: 31/03/2025                             #
###############################################*/


// {{{ ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h> // Liberaria con las funciones pricipales del lenguaje de programación 'C'.
	#include <stdlib.h> // Liberia necesaria para las funciones rand y srand. También para las funciones de reserva de memoria, realloc, calloc y malloc.
	#include <time.h> // Liberaria 100% necesaria para la generación de un número aleatorio en cada ejecución con una semilla diferente.

	
	// 1.2 Definiciones
	#define MAX_TAM 1 // Se inicializa a 1 para ver el funcionamiento.


// 1. }}}.



// {{{ ###### 2. Prototipos de funciones: ######

	// 2.1 Variables globales
	int cantidad = 0;
	int numero;
	
	// 2.2 Definición de funciones 
	int generarNumeroAleatorio();

// 2. }}}.



// {{{ ###### 3. Programa principal (función principal main): ######

int main(){
	
	// {{{ 3.1 Conseguir el número a adivinar,
	srand(time(NULL)); // La función time consigue una semilla dependiendo del tiempo actual en segundos, teniendo asi una semilal diferente en cada ejecución.
	
	int numero_Aleatorio = generarNumeroAleatorio();
	
	/// 3.1 }}}.


	// {{{ 3.2 Reservamos memoria para el número como nos piden,
	int *numeros_Introducidos = (int *)malloc(sizeof(int) * MAX_TAM); // Reservar memoria inicialmente
    if (numeros_Introducidos == NULL) {
        printf("Error al asignar memoria inicial.\n");
        return 1;
    }

	
	/// 3.2 }}}.

	// {{{ 3.3 Se crea el bucle para adivinar el número aleatorio,
	printf("Adivina el numero entre el 1 y el 1000:\n");
	
	do {
		printf("Introduce el numero: ");
		scanf("%d", &numero);
		while(getchar() != '\n');
	
        numeros_Introducidos = realloc(numeros_Introducidos, (cantidad + 1) * sizeof(int)); // cada vez que se repite el bucle se redimensiona la memoria.
		if(numeros_Introducidos == NULL){
			printf("Error al asignar la memoria.\n");
			free(numeros_Introducidos);
			return 1;
		}
		
		numeros_Introducidos[cantidad] = numero; // Se añade el número en la posición de iteración del bucle en la variable.
        cantidad++; // Se incrementa la cantidad de números introducidos en la variable.
		
		// Se comprueba si el número es mayor o menor
        if (numero < numero_Aleatorio) {
            printf("El numero es mayor.\n");
        } else if (numero > numero_Aleatorio) {
            printf("El numero es menor.\n");
        }
	
	
	} while (numero != numero_Aleatorio); // Mientras que el número introducido sea diferente al aleatorio generado, seguirá pidiendo números.

	// Mediante un bucle for, se accede a todos los numeros introducidos en la variable mediante un iterador.
    printf("\nFelicidades! Has adivinado el numero %d.\n", numero_Aleatorio);
    printf("Numeros introducidos:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d ", numeros_Introducidos[i]);
    }
    printf("\n");
    
		
	/// 3.3 }}}.
	
	
    // Y por último, se libera la memoria de la variable.
    free(numeros_Introducidos);
	return 0;
	}

/// 3. }}}.



// ###### {{{ 4. Codificación de funciones propias: ######
	
	// {{{ 4.1 Función que genera un número aleatrio al iniciar el porgrama del 1 al 1000. 
	int generarNumeroAleatorio() {
    return (rand() % 1000) + 1;
	}

	/// 4.1 }}}.


// 4. }}}.