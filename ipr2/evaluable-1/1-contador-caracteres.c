

/*###############################################
# Programa: Ejercicio1: Contador de caracteres  #
# Autor: Jesús León Romero Atienza              #
# Fecha: 01/03/2025                             #
###############################################*/


// ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h>
	#include <string.h>

	// 1.2 Definiciones
	#define MAX_TAM 51 // Un máximo de 50 usuarios + '\0' ya que hay que introducir una cadena.


// ###### 2. Prototipos de funciones: ######

	// 2.1 Variables globales
	char cadena[MAX_TAM];

	// 2.2 Definición de funciones
	int leerCadena(char cadena[], int tam);
	int cuentaCaracter (char* cadena, char caracter);


// ###### 3. Programa principal (función principal main): ######

int main(int argc, char *argv[]) {
	
	// 3.1 Si en la barra de comando no se han introducido 4 argumentos, salta un mensaje de error dando directrices del programa al usuario,
	if (argc != 4){
		printf("ERROR. Debe introducir 4 argumentos: <%s> <caracter1> <caracter2> <caracter3>", argv[0]);
		return 1;
	}
	
	// 3.2 Se verifica que los caracteres introducidos son un solo caracter,
	char caracter1 = argv[1][0];
	char caracter2 = argv[2][0];
	char caracter3 = argv[3][0];
	
	
	// ***En este caso se va a utilizar la libreria string.h ya que la función de leer cadena solo sirve para entradas en el teclado***,
	
	// Primer argumento,
	if((argv[1][0] >= 'a' && argv[1][0] <= 'z') || (argv[1][0] >= 'A' && argv[1][0] <= 'Z' )){
		if (strlen(argv[1]) == 1){
			char caracter1 = argv[1][0];
		} else {
			printf("ERROR. El argumento debe ser unico: 'a'");
			return 1;
		}
	} else {
		printf("ERROR. Se debe introducir solo caracter valido: De 'a' hasta 'Z'");
		return 1;
	}
	
	// Segundo argumento,
	if((argv[2][0] >= 'a' && argv[2][0] <= 'z') || (argv[2][0] >= 'A' && argv[2][0] <= 'Z' )){
		if (strlen(argv[2]) == 1){
			char caracter2 = argv[2][0];
		} else {
			printf("ERROR. El argumento debe ser unico: 'a'");
			return 1;
		}
	} else {
		printf("ERROR. Se debe introducir solo caracter valido: De 'a' hasta 'Z'");
		return 1;
	}
	
	// Tercer argumento,
	if((argv[3][0] >= 'a' && argv[3][0] <= 'z') || (argv[3][0] >= 'A' && argv[3][0] <= 'Z' )){
		if (strlen(argv[3]) == 1){
			char caracter3 = argv[3][0];
		} else {
			printf("ERROR. El argumento debe ser único: 'a'");
			return 1;
		}
	} else {
		printf("ERROR. Se debe introducir solo caracter valido: De 'a' hasta 'Z'");
		return 1;
	}

	
	// 3.3 Se introduce la cadena y se lee con su función correspondiente, 
	printf("Ingrese un texto de hasta 50 caracteres:\n");
	leerCadena(cadena, MAX_TAM);
	
	// 3.4 Se crea una variable que guarde el número de veces que se ha registrado el carácter escrito en la barra de comandos. Esta se iguala a la función que los cuenta.
	int ncaracter1 = cuentaCaracter(cadena, caracter1);
	int ncaracter2 = cuentaCaracter(cadena, caracter2);
	int ncaracter3 = cuentaCaracter(cadena, caracter3);

	// 3.5 Y finalmente se imprime el resultado del programa, 
	printf("\nEl caracter '%c' aparece %d\n", caracter1, ncaracter1);
	printf("\nEl caracter '%c' aparece %d\n", caracter2, ncaracter2);
	printf("\nEl caracter '%c' aparece %d\n", caracter3, ncaracter3);

    return 0;
}

// ###### 4. Codificación de funciones propias: ######

	// 4.1 Función para leer una cadena,
	int leerCadena(char cadena[], int tam){
		
		char newChar;
		int i=0;
		
		while((newChar = getchar()) != '\n' && i < tam){
			cadena[i] = newChar;
			i++;
		}
		cadena[i] = '\0';
		return i;
	}
	
	// 4.2 Función devuelve el número de veces que se encuentra el carácter en la cadena que se pasan como parámetros,
	int cuentaCaracter (char cadena[], char caracter){
		int contador = 0;
		for (int i = 0; cadena[i] != '\0'; i++) {
			if (cadena[i] == caracter) {
				contador++;
			}
		}
		return contador;
	}

	
