/* Enunciado:
El siguiente ejercicio pretende crear un programa para practicar las tablas de multiplicar. 
Las instrucciones del juego son las siguientes:
• El programa solicita al usuario la tabla mayor incluida (mínimo 2).
• Habrá 10 rondas de preguntas con operandos elegidos al azar entre el 2 y el máximo solicitado anteriormente.
• El usuario tiene 3 vidas.
• Si no introduce el resultado correcto resta una vida.
• Si introduce el resultado correcto gana un punto.
• El juego termina cuando se acaban las 10 rondas o cuando pierde todas las vidas.
• Al final de la partida deberá indicar cuantos puntos ha conseguido.
*/

/*Programa: Ejercicio A. Practica las tablas de multiplicar
Autor: Jesús León Romero Atienza
Fecha: 16/11/2024
*/

// Directivas de procesador:
#include <stdio.h>
#include <stdlib.h> // Para utilizar "rand y srand".
#include <unistd.h> // Para utilizar "getpid".


// Directivas globales:

	// Funciones por valor:
	void numerosal();
	
	
	// Función por referencia:
	int obtenerMaximo();
	int rondaCorrecta();

	// Declaración de valores:
	int maximo = 0;
	int num1 = 0;
	int num2 = 0;
	int respuesta = 0;
	int puntos = 0; 
	int vidas = 3; 
	int rondas = 0;


// Función principal main:
int main() {
	
    // Semilla para el randomizador.
    srand(getpid());

    // Obtener el número máximo de la tabla antes del inicio del juego.
    obtenerMaximo();

    // Inicio del juego, mientras sean menos de 10 rondas y se tenga mas de 0 vidas se ejcutara el programa.
    while (rondas < 10 && vidas > 0) {
        numerosal(maximo);  // Ahora vamos a convocar a la función para que nos genere los números aleatorios. Es importante poner el "maximo" dentro del parentesis para que la función trabaje con el valor obtenido en la funcion del número máximo de la tabla.
        rondaCorrecta();      // Procesar la ronda0
    }

    // Fin del juego, se va a mostrar los puntos obtenidos y un mensaje de game over como en las indicaciones.
    printf("\n      Game Over\n      %d puntos.\n", puntos);


    return 0;
}

// Función para solicitar el número máximo, se va a utilizar un "do while" porque el enunciado nos aclara que se le pida al usuario hasta que se introduzca uno mayor a 2.
int obtenerMaximo() {
    do {
        printf("\nIntroduce el maximo(minimo 2):\n");
        scanf("%d", &maximo);
    } while (maximo < 2);
    return maximo;
}

// Función para generar dos números aleatorios, con la semilla rand se va a genera un número aleatorio que se este dentro del rango del numero maximo que se ha introducido. Luego el +2 es para asegurar que esten ene le mismo rango.
void numerosal() {
    num1 = rand() % (maximo - 1) + 2;
    num2 = rand() % (maximo - 1) + 2;
}

// Función para procesar una ronda, mostrando así la multiplicación de los dos numeros aleatorios y verificando si es correcto sumando y restando vidas. Y sumando las rondas al final.
 int rondaCorrecta() {
    printf("\n%i * %i :", num1, num2);
    scanf("%d", &respuesta);

    if (respuesta == num1 * num2) {
        puntos++;
    } else {
        vidas--;
        printf("\n....Resultado incorrecto, vidas: %i\n", vidas);
    }

    rondas++;
	return rondas;
	
}