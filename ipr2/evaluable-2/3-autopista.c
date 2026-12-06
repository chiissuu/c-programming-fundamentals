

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
	#define LONGITUD_AUTOPISTA 300 // Longitud máxima de la autopista: 300km.
	#define N_A 1 // Se inicializa a 1 para ver el funcionamiento.

	typedef enum { MOTO, COCHE, CAMION } TipoVehiculo; // Enumeración que almacena el tipo de vehículo.

	typedef struct {
		char matricula[8];
		TipoVehiculo tipo;
		char conductor[50];
		int carril;
		int posicion;
		int velocidad;
	} Vehiculo; // Estructura que almacena toda la información del vehículo.

	typedef struct Nodo {
		Vehiculo vehiculo;
		struct Nodo *siguiente;
	} Nodo; // Estructura de datos que almacena



// 1. }}}.



// {{{ ###### 2. Prototipos de funciones: ######

	// 2.1 Variables globales
	Nodo *autopista = NULL; // Se inicializa en NULL y se asignará memoria dinámicamente en el programa.
	int total_recaudado = 0;
	int vehiculos_finalizados = 0;
	int numero_accidentes = 0;

	// 2.2 Definición de funciones 
	void crearVehiculo();
	int leerCadena(char* cadena, int tam);
	void mostrarEstadisticas();
	void actualizarPosiciones();


// 2. }}}.



// {{{ ###### 3. Programa principal (función principal main): ######

int main(int argc, char *argv[]){
	
	Nodo *autopista = (Nodo *)malloc(sizeof(Nodo) * N_A); // Reservar memoria inicialmente

	int opcion;
	
    do {
        printf("\n--- Menu de la Autopista ---\n");
        printf("1. Crear vehiculo\n");
        printf("2. Actualizar posiciones\n");
        printf("3. Finalizar programa\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
		while(getchar() != '\n');
		
        switch (opcion) {
            case 1:
                crearVehiculo();
                break;
            case 2:
                actualizarPosiciones();
                break;
            case 3:
                mostrarEstadisticas();
				return 0;
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 3);

    while (autopista) {
        Nodo *temp = autopista;
        autopista = autopista->siguiente;
        free(temp);
    }
	return 0;
	}

/// 3. }}}.



// ###### {{{ 4. Codificación de funciones propias: ######
	
	// {{{ 4.1 Función que sirve para leer una línea dinámica, en este caso el nombre del conductor y su matricula.
	int leerCadena(char* cadena, int tam){
		char newChar;
		int i=0;

		while((newChar = getchar()) != '\n' && i<tam){
			cadena[i] = newChar;
			i++;
		}
		cadena[i] = '\0';
		return i;
	}


	// 4.1 }}}.
	
	// {{{ 4.2 Función qur sirve para añadir toda la información sobre un nuevo vehículo creando también un nuevo nodo de posición.
	void crearVehiculo() {
		
		Vehiculo nuevo;
		
		printf("Ingrese matricula: ");
		leerCadena (nuevo.matricula, 8);
		
		
		printf("Tipo de vehiculo (0=Moto, 1=Coche, 2=Camion): ");
		int tipo;
		scanf("%d", &tipo);
		while(getchar() != '\n');
		nuevo.tipo = tipo;
		
		printf("Nombre del conductor: ");
		leerCadena(nuevo.conductor, 50);


		printf("Carril (1-3): ");
		scanf("%d", &nuevo.carril);
		while(getchar() != '\n');

		printf("Velocidad (km/iteracion): ");
		scanf("%d", &nuevo.velocidad);
		while(getchar() != '\n');
		
		nuevo.posicion = 0; 
		Nodo *nuevoNodo = (Nodo *)malloc(sizeof(Nodo));
		nuevoNodo->vehiculo = nuevo;
		nuevoNodo->siguiente = autopista;
		autopista = nuevoNodo;
		}
	

	// 4.2 }}}.


	// {{{ 4.3 Función que actualiza la posición de los vehículos después de añadirlos.
	void actualizarPosiciones() {
    Nodo *actual = autopista;
    while (actual != NULL) {
        actual->vehiculo.posicion = actual->vehiculo.velocidad + actual->vehiculo.posicion;
        actual = actual->siguiente;
    }

    // Bulce para detectar las colisiones.
    actual = autopista;
    while (actual != NULL) {
        Nodo *comparar = actual->siguiente;
        Nodo *anterior = actual;
        while (comparar != NULL) {
            if (actual->vehiculo.posicion == comparar->vehiculo.posicion &&
                actual->vehiculo.carril == comparar->vehiculo.carril) {
                printf("Accidente entre %s y %s en la posicion %d\n",
                       actual->vehiculo.matricula, comparar->vehiculo.matricula,
                       actual->vehiculo.posicion);
                numero_accidentes++;
                // Y elimina a ambos vehículos de la lista,
                anterior->siguiente = comparar->siguiente;
                free(comparar);
                comparar = anterior->siguiente;
                break;
            }
            anterior = comparar;
            comparar = comparar->siguiente;
        }
        actual = actual->siguiente;
    }

    // Detectar vehículos que completaron el recorrido
    Nodo *previo = NULL;
    actual = autopista;
    while (actual != NULL) {
        if (actual->vehiculo.posicion >= LONGITUD_AUTOPISTA) { // Si su posición es mayor a la de la autopista se actualizan sus estadísticas.
			int peaje;
			if (actual->vehiculo.tipo == MOTO) {
				peaje = 5;
			} else if (actual->vehiculo.tipo == COCHE) {
				peaje = 10;
			} else if (actual->vehiculo.tipo == CAMION) {
				peaje = 20;
			}
            total_recaudado = peaje + total_recaudado;
            vehiculos_finalizados++;
            printf("Vehiculo %s completo el recorrido y pago %d€ de peaje.\n",
                   actual->vehiculo.matricula, peaje);
            // Y se elimina vehículo de la lista
            if (previo == NULL) {
                autopista = actual->siguiente;
                free(actual);
                actual = autopista;
            } else {
                previo->siguiente = actual->siguiente;
                free(actual);
                actual = previo->siguiente;
            }
        } else {
            previo = actual;
            actual = actual->siguiente;
        }
    }
}
	
	// 4.3 }}}.


	// {{{ 4.4 Función que muestra las estdísticas finales de la autopista cuando se solicita.
	void mostrarEstadisticas() {
		printf("--- Estadisticas Finales ---\n");
		printf("Vehiculos que completaron el recorrido: %d\n", vehiculos_finalizados);
		printf("Total recaudado en peajes: %d€euros\n", total_recaudado);
		printf("Numero de accidentes: %d\n", numero_accidentes);
	}

	// 4.4 }}}.


// 4. }}}.