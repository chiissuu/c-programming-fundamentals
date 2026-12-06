/* Enunciado:
Realiza un programa que almacene una lista de nombres en un array de cadenas (matriz de caracteres).
El programa deberá comprobar que el nombre introducido no está repetido. Se podrán guardar un
máximo de 15 nombres y cada nombre podrá tener como máximo 10 caracteres. El programa deberá
presentar un menú con las siguientes opciones:
1- Introducir nombre
2- Mostrar nombres
3- Salir
A la hora de introducir nombre deberá comprobar si está repetido, en ese caso simplemente no lo
guardará y mostrará un mensaje por pantalla. Si el nombre contiene más de 10 caracteres guardará los
1o primeros y desechará los demás.
El programa acaba cuando se pulsa salir o cuando se han introducido los 15 nombres, en cuyo caso antes
de salir mostrará todos los nombres por pantalla.
Deberá utilizar las siguientes funciones:

//compara dos nombres y devuelve 1 si son diferentes y 0 si son
// iguales. Los dos prototipos son equivalentes
int sonDiferentes(char *nombre1, char * nombre2);
int sonDiferentes (char nombre1[], char nombre2[]);

//muestra todos los nombres guardados
void muestraNombres(char nombres[][11], int numeroNombres);

//devuelve 1 si encuentra el nombre en el array
//recibe como parametros la matriz, el número de nombres que contiene
//la matriz y la cadena a comprobar. Los dos prototipos son
equivalentes
int estaRepetido(char nombres[][11], int numeroNombres, char*
nuevoNombre );
int estaRepetido(char nombres[][11], int numeroNombres, char
nuevoNombre []);

//presenta el menu y devuelve una opción válida
int menu()
*/






/*Programa: Ejercicio A. Lista de Nombres
Autor: Jesús León Romero Atienza
Fecha: 16/12/2024
*/





// Directivas de procesador:

	// Liberarias
	#include <stdio.h>

	// Definiciones
	#define MAX_NOMBRES 15 // Una cadena que define los nombres que se pueden incluir.
	#define MAX_LONGITUD 10 // Longitud máxima del array que representa el nombre del jugador.


	// Prototipos de funciones
	int sonDiferentes(char nombre1[], char nombre2[]);
	void muestraNombres(char nombres[][11], int numeroNombres);
	int estaRepetido(char nombres[][11], int numeroNombres, char *nuevoNombre);
	int estaRepetido(char nombres[][11], int numeroNombres, char nuevoNombre[]);
	int menu();


// Función principal main:
int main() {
	
	// Declaración de valores:
	char nombres[MAX_NOMBRES][11]; // Array para los caracteres de los nombres (10 caracteres + '\0').
    int numeroNombres = 0; // Contador de nombres guardados.
    char nuevoNombre[11]; // Un espcio temporal para nuevo nombre.
    int opcion;

	//Programa:
	do {
        opcion = menu();

        switch (opcion) {
            case 1: // Introducir nombre
                if (numeroNombres >= MAX_NOMBRES) {
                    printf("No se pueden introducir más nombres. La lista está llena.\n");
                    break;
                }
                printf("Introduce un nombre\n       ");
                scanf("%10s", nuevoNombre); // Leer como máximo 10 caracteres.

                // Comprobar si el nombre está repetido.
                if (estaRepetido(nombres, numeroNombres, nuevoNombre)) { // No se pone & en nuevoNombre ya que causa error de compilación.
                    printf("El nombre '%s' esta repetido\n", nuevoNombre);
                } else {
					
                    // Guardar el nombre en la lista.
                    int i;
                    for (i = 0; i < MAX_LONGITUD && nuevoNombre[i] != '\0'; i++) {
                        nombres[numeroNombres][i] = nuevoNombre[i];
                    }
                    nombres[numeroNombres][i] = '\0'; // Terminar la cadena con '\0'.
                    numeroNombres++;
                }
                break;

            case 2: // Mostrar nombres.
                muestraNombres(nombres, numeroNombres);
                break;

            case 3: // Salir.
                printf("Saliendo del programa\n");
                break;

            default: // Cualquier valor que no sea 1, 2 o 3.
                printf("Opcion no valida, intentalo de nuevo\n");
                break;
        }
    } while (opcion != 3 && numeroNombres < MAX_NOMBRES); // Mientras que el usuario no seleccione la tercera opción de salir o no haya mas espacio para añadir nombres, se seguirá ejecucatando el menú.

    if (numeroNombres == MAX_NOMBRES) {
        printf("Lista llena, estos son los jugadores almacenados:\n");
        muestraNombres(nombres, numeroNombres);
    }

    return 0;
}


//Desarollo de funciones:


	// Muestra todos los nombres guardados.
	void muestraNombres(char nombres[][11], int numeroNombres) {
		if (numeroNombres == 0) {
			printf("La lista de nombres está vacía.\n");
		} else {
			//"i" va a controlar el número de nombre que se esta imprimiendo sumando 1 para imprimir el siguiente.
			printf("Lista de nombres guardados:\n");
			for (int i = 0; i < numeroNombres; i++) {
				printf("%s\n", nombres[i]);
			}
		}
	}

	// Devuelve 1 si encuentra el nombre en el array, 0 en caso contrario.
	int estaRepetido(char nombres[][11], int numeroNombres, char *nuevoNombre) { // Puntero en "nuevoNombre" para que envie la información al main.
		for (int i = 0; i < numeroNombres; i++) {
			
			//SI en la función, sonDiferentes se ha devuelto un 0 (estan repetidos) devuelve un 1 a estaRepetido.
			if (sonDiferentes(nombres[i], nuevoNombre) == 0) { 
				return 1; // Devuleve un 1 si esta repetido.
			}
		}
		return 0; // No está repetido
	}
	
	// Compara dos jugadores y devuelve 1 si son diferentes y 0 si son iguales.
	int sonDiferentes(char nombre1[], char nombre2[]) { 
		int i = 0;
		
		while (nombre1[i] != '\0' && nombre2[i] != '\0') {
			if (nombre1[i] != nombre2[i]) {
				return 1; // Diferentes
			}
			i++;
		}
		
		// Si ambas cadenas tienen la misma longitud y todos sus caracteres hasta ese punto son iguales, devuelve 0.
		if (nombre1[i] == '\0' && nombre2[i] == '\0') {
			return 0; // Entonces, son iguales.
		}
		
		return 1; // Son diferentes.
	}

	// Menú y devuelve una opción válida.
	int menu() {
		int opcion;
		printf("\nIntroduce una opcion\n");
		printf("1 - Introducir jugador\n");
		printf("2 - Mostrar jugadores\n");
		printf("3 - Salir\n          ");
		scanf("%d", &opcion);
		return opcion;
	}