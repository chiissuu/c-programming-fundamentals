

/*###############################################
# Programa: Ejercicio3T3 malloc(), realloc().	#
# Autor: Jesús León Romero Atienza              #
# Fecha: 18/03/2025                             #
###############################################*/


// {{{ ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h>
	#include <stdlib.h> 

	
	// 1.2 Definiciones y estructuras
	#define N_A 1 // A 1 para ver el funcionamiento.
	#define MAX_NOMBRE 50 // Se inicializa a 1 para ver el funcionamiento.

	typedef struct Cliente {
		char nombre[MAX_NOMBRE];
		struct Cliente *siguiente;
	} Cliente;

	typedef struct {
		Cliente *frente;
		Cliente *final;
	} Cola;



// 1. }}}.



// {{{ ###### 2. Prototipos de funciones: ######

	// 2.1 Variables globales

	// 2.2 Definición de funciones 
	void inicializarCola(Cola *cola);
	int esVacia(Cola *cola);
	void encolar(Cola *cola, char *nombre);
	void desencolar(Cola *cola);
	void mostrarCola(Cola *cola);
	void liberarCola(Cola *cola);
	void mostrarMenu();
	char* leeLineaDinamica();




// 2. }}}.



// {{{ ###### 3. Programa principal (función principal main): ######

int main() {
    Cola cola;
    inicializarCola(&cola);
    int opcion;

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        while(getchar() != '\n'); // Limpiar el buffer de entrada
        switch (opcion) {
            case 1:
			    char* nombre;
                printf("Nombre del cliente: ");
				nombre = leeLineaDinamica();
                encolar(&cola, nombre);
                break;
            case 2:
                desencolar(&cola);
                break;
            case 3:
                mostrarCola(&cola);
                break;
            case 4:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 4);

    liberarCola(&cola);
    return 0;
}

/// 3. }}}.



// ###### {{{ 4. Codificación de funciones propias: ######
	
	// 4.1 Función para buscar un carácter en la lista.
	char* leeLineaDinamica(){
		
		int i = 0;
		int newChar;
		
		// Se asigna un valor inicial de memoria dinámica a la cadena.
		char* cadena = (char *) malloc (sizeof(char) * N_A);
		
		if (cadena == NULL) {
			printf("\nError al asignar memoria.\n");
			return NULL;
		}
		
		while((newChar = getchar()) != '\n'){
			cadena[i] = newChar;
			i++;
			if (i >= sizeof(char) * N_A){ // Si el iterador es mayor o igual al valor actual de la memoria se añade más.
				cadena = (char *) realloc(cadena, 1 + sizeof(char));
			}
		}
		
		cadena[i] = '\0';
		return cadena;
		
	}
	
	// 4.2 Función que inicializa la cola. 
	void inicializarCola(Cola *cola) {
      cola->frente = NULL;
      cola->final = NULL;
	}

	// 4.3 Función que sirve para comprobar si la cola esta vacia para futuras funciones.
	int esVacia(Cola *cola) {
      return (cola->frente == NULL);
	}

	// 4.4 Función para encolar un nuevo cliente con memoria dinámica.
	void encolar(Cola *cola, char *nombre) {
		Cliente *nuevoCliente = (Cliente *)malloc(sizeof(Cliente));
		if (nuevoCliente == NULL) {
			printf("Error: No se pudo asignar memoria.\n");
			return;
		}

		// Copiar manualmente sin strcpy ni strlen
		int i = 0;
		while (nombre[i] != '\0' && i < MAX_NOMBRE - 1) {
			nuevoCliente->nombre[i] = nombre[i];
			i++;
		}
		nuevoCliente->nombre[i] = '\0'; // Agregar terminador nulo

		// Manejo de la cola
		nuevoCliente->siguiente = NULL;
		if (esVacia(cola)) {
			cola->frente = nuevoCliente;
			cola->final = nuevoCliente;
		} else {
			cola->final->siguiente = nuevoCliente;
			cola->final = nuevoCliente;
		}

		printf("Cliente '%s' agregado a la cola.\n", nuevoCliente->nombre);
	}


	// 4.5 Función para desencolar y liberar la memoria de los nombres de los clientes atendidos.
	void desencolar(Cola *cola) {
		if (esVacia(cola)) {
			printf("La cola está vacía.\n");
			return;
		}
		Cliente *clienteAtendido = cola->frente;
		printf("Atendiendo a '%s'.\n", clienteAtendido->nombre);
		
		cola->frente = clienteAtendido->siguiente;
		
		free(clienteAtendido->nombre); // Liberar memoria del nombre
		free(clienteAtendido); // Liberar memoria del nodo
		
		if (cola->frente == NULL) {
			cola->final = NULL;
		}
	}

	// 4.6 Función que sirve para mostrar la cola.
	void mostrarCola(Cola *cola) {
      if (esVacia(cola)) {
          printf("La cola está vacia.\n");
          return;
      }
      printf("Clientes en la cola:\n");
      Cliente *actual = cola->frente;
      while (actual != NULL) {
          printf("- %s\n", actual->nombre);
          actual = actual->siguiente;
      }
  }

	// 4.7 Función para finalmente liberar la cola.
	void liberarCola(Cola *cola) {
      while (!esVacia(cola)) {
          desencolar(cola);
      }
	}
  
  // 4.8 Función para mostar el menú con las indicaciones del programa.
  void mostrarMenu() {
      printf("\n1. Agregar cliente\n");
      printf("2. Atender cliente\n");
      printf("3. Mostrar cola\n");
      printf("4. Salir\n");
      printf("Elige una opcion: ");
  }



// 4. }}}.