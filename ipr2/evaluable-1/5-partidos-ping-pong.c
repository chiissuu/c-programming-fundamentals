

/*###############################################
# Programa: Ejercicio5: Partidos Ping Pong	    #
# Autor: Jesús León Romero Atienza              #
# Fecha: 01/03/2025                             #
###############################################*/


// ###### 1. Instrucciones de precompilación: ######

	#include <stdio.h>

// ###### 2. Definiciones y estructuras ######
	
	#define MAX_TAM 4 // Como máximo 4 jugadores.
	
	typedef struct { // Estructura para almacenar los datos de los jugadores.
	char nombre[20];
	char apellidos[30];
	int edad;
	} jugador_t;
	
	typedef struct { // Estructura para almacenar los datos del horario.
	char dia;
	char mes;
	int anio;
	int hora;
	int minutos_i; 
	} partido_t;

// ###### 3. Variables globales ######

	jugador_t jugadores[MAX_TAM];
	partido_t partido;

// ###### 4. Prototipos de funciones ######

	int leerCadena(char cadena[], int tam);
	void introducirJugadores();
	void introducirHorario();
	void listarPartidos();

// ###### 5. Programa principal (función principal main): ######

int main(int argc, char *argv[]) {
	
	introducirJugadores();
	introducirHorario();
	listarPartidos();
		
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
	
	// 6.2 Función para introducir los jugadores,
	void introducirJugadores(){
	    for (int i = 0; i < MAX_TAM; i++) {
			printf("\n--- Información jugador %d ---\n", i + 1);
			printf("Ingrese nombre del jugador: ");
			leerCadena(jugadores[i].nombre, 20);
			printf("Ingrese apellidos del jugador: ");
			leerCadena(jugadores[i].apellidos, 30);
			printf("Ingrese edad del jugador: ");
			scanf("%d", &jugadores[i].edad);
			getchar();
		}
	}
	
	// 6.3 Función para introducir los horarios,
	void introducirHorario(){
		printf("\n--- Horario del torneo ---\n");
		printf("Ingrese el dia del torneo: \n");
		scanf("%d", &partido.dia);
		getchar();
		printf("Ingrese el mes del torneo: \n");
		scanf("%d", &partido.mes);
		getchar();
		printf("Ingrese el año del torneo: \n");
		scanf("%d", &partido.anio);
		getchar();
		printf("Ingrese la hora de inicio del primer partido: \n");
		scanf("%d", &partido.hora);
		getchar();
		printf("Ingrese los minutos de incio del primer partido: \n");
		scanf("%d", &partido.minutos_i);
		getchar();
		}
	
	// 6.4 Función para finalmnete listar los partidos,
	void listarPartidos(){
		printf("\nLista de partidos:\n");
		
		// Se crean dos variables, una para la hora y los minutos.
		// Esto se hace para que al pasar de 60 minutos se cambie de hora y se actualizen los minutos en ella.
		int hora = partido.hora;
		int minutos = partido.minutos_i;
		
		// Variable que lleva el conteo de partidos.
		int partido_num = 1;

		// Bucle while que va a imprimir los partidos.
		int i = 0;
		int j = 1;
		
		while (partido_num <= 6) {
			printf("Partido %d: %s %s vs %s %s - Fecha: %02d/%02d/%d %02d:%02d\n",  //Con el %02d se lográ que si se ha introducido 1 se complete a 01.
				   partido_num++, 
				   jugadores[i].nombre, jugadores[i].apellidos,
				   jugadores[j].nombre, jugadores[j].apellidos,
				   partido.dia, partido.mes, partido.anio, 
				   hora, minutos);

			// Se suman 30 minutos después del primer bucle, si se superan 60 minutos, se restan a 60 dando el equivalente de minutos y se suam una hora.
			minutos += 30;
			if (minutos >= 60) {
				minutos -= 60;
				hora++;
			}
			
			// Para los emparejamientos de los jugadores, la variable j va a emparejar a todos los jugadores hasta llegar a 4.
			// Luego con la variable i se va a pasar al próximo jugador al completar este bucle.
			// Y por último se reinicia j para que comience desde el siguiente jugador para que se eviten parejas ya completadas.
			j++;
			if (j == MAX_TAM) {
				i++;
				j = i + 1;
			}
		}
	}