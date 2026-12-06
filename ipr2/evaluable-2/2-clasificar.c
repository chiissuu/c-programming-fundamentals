

/*###############################################
# Programa: Ejercicio2Práctica2 clasificar		#
# Autor: Jesús León Romero Atienza              #
# Fecha: 31/03/2025                             #
###############################################*/


// {{{ ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h> // Liberaria con las funciones pricipales del lenguaje de programación 'C'.
	#include <stdlib.h> // Liberaria con las funciones para la reserva de memoria dinámica: malloc, calloc y realloc.
	
	// 1.2 Definiciones y estructuras
	#define MAX_TAM 1 // Se inicializa a 1 para ver el funcionamiento.

	typedef struct { // Estructura de datos que va a almacenar el caracter en cuestión y su frecuencia de aparición.
		char caracter;
		int frecuencia;
	} CharInfo;


// 1. }}}.



// {{{ ###### 2. Prototipos de funciones: ######

	// 2.1 Variables globales
    int tam = 0;

	// 2.2 Definición de funciones 
	int buscarCaracter(CharInfo *lista, int tam, char c);
	int tamCadena(char* cadena);


// 2. }}}.



// {{{ ###### 3. Programa principal (función principal main): ######

int main(int argc, char *argv[]){
	
	// {{{ 3.1 Verificación de argumentos de la barra de comandos,
	if (argc < 2) {
        printf("ERROR. Se debe introducir al menos un caracter. Ej: <%s> <caracter1> ... \n", argv[0]);
        return 1;
    }

	/// 3.1 }}}.


	// {{{ 3.2 Reserva de memoria para la estructura,
	CharInfo *lista = (CharInfo *)malloc(sizeof(CharInfo) * MAX_TAM); // Reservar memoria inicialmente
    if (lista == NULL) {
        printf("Error al asignar memoria inicial.\n");
        return 1;
    }
	
	// 3.2 }}}.

	
	// {{{ 3.3 El bucle for que desarolla todo el programa.
	for (int i = 1; i < argc; i++) {
		
		// Como nos dice el enunciado, si el argumento tiene más de un carácter, no se tendrá en cuenta.
        if (tamCadena(argv[i]) != 1) {
            continue; // He implementado la función continue ya que para saltarse una iteración de un bucle se utiliza la función "continue". Saltandose de esta forma si un argumento tiene más de un carácter.
        }

        char c = argv[i][0]; // el carácter c es el carácter de cada iteración.
		
        // Buscar si el carácter ya existe en la lista.
        int idx = buscarCaracter(lista, tam, c);

        if (idx != -1) { // Si el carácter ya está en la lista, se incrementa su frecuencia.
            lista[idx].frecuencia++;
        } else { // Si no está en la lista, se agrega.
            tam++;
            lista = realloc(lista, tam * sizeof(CharInfo));
            lista[tam - 1].caracter = c;
            lista[tam - 1].frecuencia = 1;
        }
    }
	
	// 3.3 }}}.


	// {{{ 3.4 Mostrar los caracteres repetidos y sus frecuencias
    printf("Caracteres repetidos y sus frecuencias:\n");
    for (int i = 0; i < tam; i++) {
        if (lista[i].frecuencia == 1) {
            printf("'%c' aparece 1 vez\n", lista[i].caracter);
        } else {
            printf("'%c' aparece %d veces\n", lista[i].caracter, lista[i].frecuencia);
        }
    }
	
	// 3.4 }}}.


    // Por último, se libera la memoria reservada.
    free(lista);

	return 0;
	}
	
	


/// 3. }}}.



// ###### {{{ 4. Codificación de funciones propias: ######
	
	// {{{ 4.1 Función para buscar un carácter en la lista.
	int buscarCaracter(CharInfo *lista, int tam, char c) {
		for (int i = 0; i < tam; i++) {
			if (lista[i].caracter == c) {
				return i;  // Devolver el índice del carácter encontrado
			}
		}
		return -1;  // Si no lo encontramos, devuelve -1 para que no haya coincidencias.
	}

	/// 4.1 }}}.


	// {{{ 4.2 Función para calcular el tamaño de una cadena.
	int tamCadena(char* cadena) {
		int i = 0;
		while (cadena[i] != '\0') {
			i++;
		}
		return i;
	}
	
	/// 4.2 }}}.


// 4. }}}.