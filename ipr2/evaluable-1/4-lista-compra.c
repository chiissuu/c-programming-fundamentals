

/*###############################################
# Programa: Ejercicio4: Lista de la compra	    #
# Autor: Jesús León Romero Atienza              #
# Fecha: 01/03/2025                             #
###############################################*/


// ###### 1. Instrucciones de precompilación: ######

	#include <stdio.h>
	#include <stdlib.h> // Librerias para pasar cadenas a números.



// ###### 2. Definiciones y estructuras ######
	
	#define MAX_TAM 10 // Un máximo de 10 ingredientes.

	typedef struct {
	char nombre[20];
	float cantidad;
	int medida;
	} ingredientes_t;

// ###### 3. Variables globales ######

	ingredientes_t listaCompra[MAX_TAM];
	int totalIngredientes = 0;

// ###### 4. Prototipos de funciones ######

	int leerCadena(char cadena[], int tam);
	int agregarIngrediente();
	int listarIngredientes();
	int eliminarIngrediente();
	int compararCadena(char cadena1[], char cadena2[]);

// ###### 5. Programa principal (función principal main): ######

int main(int argc, char *argv[]) {
	
    int opcion;
	
    do {
        printf("\n--- Lista de la compra ---\n");
        printf("1-LISTAR\n");
        printf("2-INTRODUCIR\n");
        printf("3-ELIMINAR\n");
		printf("0-SALIR\n");
        printf("Selecciona una opcion: ");
        scanf("%d", &opcion);
        getchar(); 

        switch (opcion) {
            case 1:
				listarIngredientes();
                break;
            case 2:
				agregarIngrediente();
                break;
            case 3:
				eliminarIngrediente();
                break;
			case 0: 
			    printf("Saliendo del progxrama...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 0);


    return 0;
}

// ###### 6. Codificación de funciones propias: ######

	// 6.1 Función para leer cadenas de caracteres,
		int leerCadena(char cadena[], int tam){
		
		char newChar;
		int i = 0;
		
		while((newChar = getchar()) != '\n' && i < tam){
			cadena[i] = newChar;
			i++;
		}
		cadena[i] = '\0';
		return i;
	}

	// 6.2 Función para introducir un ingrediente,
	int agregarIngrediente(){
		
	// Si el total de ingredientes supera el límite impuesto se informa de que la lista de la compra esta llena.
	if (totalIngredientes >= MAX_TAM) {
		printf("La lista de la compra esta llena.\n");
		return 1;
	}
	
	ingredientes_t nuevoIngrediente;
	
	// Se ingresa la información del ingrediente.
	printf("Introduce nombre del ingrediente: ");
	leerCadena(nuevoIngrediente.nombre, 20);
	
	printf("¿Que cantidad desea introducir?: ");
	scanf("%f", &nuevoIngrediente.cantidad);
	getchar();
	
	do {
		printf("Introduzca '0' para gramos, '1' para unidades: ");
        scanf("%d", &nuevoIngrediente.medida);
		getchar();
		
        if (nuevoIngrediente.medida != 0 || nuevoIngrediente.medida != 1) {
            printf("Opción inválida. Debe ser 0 o 1.\n");
        }
				
	} while(nuevoIngrediente.medida != 0 || nuevoIngrediente.medida != 1);

	// Se añade un nuevo libro a la variable totalIngredientes y se informa de ello.******
	listaCompra[totalIngredientes++] = nuevoIngrediente;
	printf("Ingrediente agregado con exito.\n");
	return 0;
	}



	// 6.3 Función para listar los ingredientes,
	int listarIngredientes(){
	
		// Si no hay ingredientes para listar, se informara de ello.
		if (totalIngredientes == 0) {
			printf("No hay ingredientes para listar.\n");
			return 1;
		}
		
		// Medinate un bucle for, se pasa con el iterador por toda la información de los ingredientes.
		printf("\nHay %d ingredientes en la lista:\n", totalIngredientes);
    for (int i = 0; i < totalIngredientes; i++) {
        printf("\n%s, %.2f ", listaCompra[i].nombre, listaCompra[i].cantidad);

        if (listaCompra[i].medida == 0) {
            printf("gr.\n");
        } else {
            printf("unidades.\n");
        }
	}
	return 0;
	}
	// 6.4 Función para eliminar ingredientes de la lista,
	int eliminarIngrediente(){
		
		if(totalIngredientes == 0){
			printf("No hay ingredientes para eliminar.");
			return 1;
		}
		
		char nombreEliminar[20];
		printf("Introduce el nombre del ingrediente a eliminar: ");
		leerCadena(nombreEliminar, 20);

		int encontrado = 0;
		
		for (int i = 0; i < totalIngredientes; i++) {
			if (compararCadena(listaCompra[i].nombre, nombreEliminar) == 0) {
				encontrado = 1;
				for (int j = i; j < totalIngredientes - 1; j++) {
					listaCompra[j] = listaCompra[j + 1];
				}
				totalIngredientes--;
				printf("Ingrediente eliminado.\n");
				return 1;
			}
		}

		if (encontrado == 0) {
			printf("Ingrediente no encontrado en la lista.\n");
    }
	return 0;
	}
	
	// 6.5 Función para comparar lo que quiere eliminar el usuario con lo que ha introducido anteriormente.
	int compararCadena(char cadena1[], char cadena2[]){
		int longCadena1 = 0;
		int longCadena2 = 0;
		
		while(cadena1[longCadena1] != '\0'){
			longCadena1++;
		}
		
		while(cadena2[longCadena2] != '\0'){
			longCadena2++;
		}
		
	if(longCadena1 == longCadena2){
		for(int pos = 0; pos < longCadena1 ; pos++){
			if(cadena1[pos] != cadena2[pos]){
			return 1;
			}
		}
		return 0;
		
	}
	}