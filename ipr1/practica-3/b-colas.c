/* Enunciado:
El alumno ha de implementar un sistema de gestión de colas mediante un array. Una cola es una
estructura de datos que almacena múltiples elementos y sigue el patrón de First Input First Output (FIFO)
que significa que el primer elemento encolado es el primer elemento en salir. Implementaremos una cola
de números enteros sobre un array finito (cuya longitud es de 10 elementos) y dos funciones, una para
encolar y otra para desencolar. La función de encolar se encargará de añadir un elemento nuevo al final
de la cola (al final de los valores del array). La función para desencolar se encargará de extraer el primer
elemento de la cola (el primer valor del array) y mover todos los valores de la cola una posición hacia
delante, finalmente la función devuelve el elemento extraído inicialmente de la cola. Este ejercicio
reforzará el aprendizaje del alumno con el movimiento de elementos en un array.
Hay que implementar una interfaz de usuario básica para probar el correcto funcionamiento de la cola.
La interfaz tiene la siguiente forma:
Prueba de funcionamiento de la cola.
1. Encolar
2. Desencolar
3. Salir
La primera opción pide un número entero al usuario para encolarlo, la segunda opción desencola
el primer elemento de la cola y la tercera opción termina el programa.
Los prototipos de funciones a implementar:
// Esta función recibe como parámetro el array de la cola, la longitud
de la cola como puntero que variará tras encolar, la longitud máxima
del array y el valor a encolar.
void encolar(int *cola, int *longitud, int longitudArray, int valor);
//Esta función recibe como parámetro el array de la cola y el puntero
a la longitud de la cola que variará tras desencolar.
int desencolar(int *cola, int *longitud);
// Esta función imprime el menú y devuelve la opción elegida como
resultado.
int mostrarMenuConResultado();

Prototipos de funciones auxiliares a implementar (opcionales):
// Esta función es para inicializar el array con ceros, que ayuda a
inspeccionar mejor el estado del array con la función de mostrarArray.
void inicialziarArray(int *array, int longitudArray);

//Esta función sirve para inspeccionar el estado del array, lo que
ayuda a revisar el correcto funcionamiento de la cola.
void mostrarArray(int *array, int longitudArray);

*/






/*Programa: Ejercicio B. Colas
Autor: Jesús León Romero Atienza
Fecha: 16/12/2024
*/





// Directivas de procesador:

	// Liberarias
	#include <stdio.h>

	// Definiciones
	#define MAX_LONGITUD 10 // Longitud máxima del array que representa la cola, 10 huecos a rellenar).


// Prototipos de las funciones principales
	void encolar(int *cola, int *longitud, int valor);
	int desencolar(int *cola, int *longitud);
	int mostrarMenuConResultado();

// Prototipos de funciones auxiliares
	void inicializarArray(int *array);
	void mostrarArray(int *array);


// Función principal main:
int main() {

	// Declaración de valores:
	int cola[MAX_LONGITUD]; // Array que representa la cola.
    int longitud = 0; // Número de elementos en la cola actualmente.
    int opcion;

    inicializarArray(cola);

    do {
        printf("\nPrueba de funcionamiento de la cola.\n");
        printf("1. Encolar\n");
        printf("2. Desencolar\n");
        printf("3. Salir\n");
        opcion = mostrarMenuConResultado();

        switch (opcion) {
            case 1: { // Encolar
                if (longitud >= MAX_LONGITUD) {
                    printf("La cola está llena\n"); // Si se han introducido mas de 10 elementos en la cola, suelta un mensaje de error.
                } else {
                    int valor;
                    printf("Introduzca un valor entero a encolar: ");
                    scanf("%d", &valor);
                    encolar(cola, &longitud, valor);
                    printf("Encolado el valor %d\n", valor);
                    printf("Longitud de la cola: %d\n", longitud);
                }
                mostrarArray(cola);
                break;
            }
            case 2: { // Desencolar
                if (longitud <= 0) {
                    printf("Cola vacia, no se puede encolar.\n");
                } else {
                    int valor = desencolar(cola, &longitud);
                    printf("Valor desencolado: %d\n", valor);
                    printf("Longitud de la cola: %d\n", longitud);
                }
                mostrarArray(cola);
                break;
            }
            case 3: {// Salir
                printf("Saliendo del programa\n");
                break;
			}
            default:{
                printf("Opcion no valida, intentalo de nuevo\n");
			}
        }
    } while (opcion != 3); // Hasta que el usuario no elija la tercera opción, se seguira ejecutando. 

    return 0;
}

//Desarollo de funciones:

	// Función para encolar un valor en la cola.
	void encolar(int *cola, int *longitud, int valor) {
		if (*longitud < MAX_LONGITUD) {
			cola[*longitud] = valor; // Añadir el valor introducido al final de la cola.
			(*longitud)++;
		}
	}

// Función para desencolar un valor de la cola.
int desencolar(int *cola, int *longitud) {
    if (*longitud > 0) {
        int valor = cola[0]; // Almacenar el primer valor de la cola.
        for (int i = 1; i < *longitud; i++) {// Mueve todos los elementos una posición hacia adelante.
            cola[i - 1] = cola[i];
        }
        (*longitud)--; // Reducir la longitud de la cola por 1.
        return valor;
    }
    return -1; // // En este caso se va a devolver -1 ya que queremos que sea un mensaje de error. No devolvemos 0 ya que ha dado errores aunque tendría que ser totalemnete válido.

}
	// Función para mostrar el menú y devolver la opción seleccionada.
	int mostrarMenuConResultado() {
		int opcion;
		printf("Introducir opcion: ");
		scanf("%d", &opcion);
		return opcion;
	}

	// Función para inicializar un array con ceros.
	void inicializarArray(int *array) {
		for (int i = 0; i < MAX_LONGITUD; i++) {
			array[i] = 0;
		}
	}

	// Función para mostrar el estado del array (cola) al final de cada opción.
	void mostrarArray(int *array) { 
		printf("Estado de la cola:\n(");
		for (int i = 0; i < MAX_LONGITUD; i++) { //for que lee e imprime organizazdamente los números de la cola.
			printf("%d", array[i]);
			if (i < MAX_LONGITUD - 1) {
				printf(", ");
			}
		}
		printf(")\n");
	}
