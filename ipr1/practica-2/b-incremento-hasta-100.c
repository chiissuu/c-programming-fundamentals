/* Enunciado:
Se pretende realizar un juego en el que el usuario, empezando desde el 1, debe llegar
exactamente al número 100 siguiendo ciertas normas. Para ello el programa debe guiar al
usuario y mostrar el progreso en cada paso.
Normas:
• En cada turno el usuario puede incrementar su número en 5 ó 3 unidades o puede
multiplicarlo por 2.
• Existe un límite de 8 operaciones para alcanzar el número 100.
Condiciones de finalización del juego:
• Si el usuario alcanza exactamente el 100 el programa debe mostrar un mensaje de
éxito y acabar.
• Si el usuario supera el 100 o utiliza más de las operaciones permitidas el programa
debe mostrar un mensaje de derrota y terminar.
• Debe mostrarse al usuario una sugerencia cuando su número sea superior a 50 para
que use la opción sumar y evitar superar el 100.
*/

/*Programa: Ejercicio B- Incremento hasta 100
Autor: Jesús León Romero Atienza
Fecha: 16/11/2024
*/

// Directivas de procesador:
#include <stdio.h>

// Función principal main:

int main() {
	
	// Directivas globales:
	
		// Funciones por valor:
		void mostrarInstruccionesIniciales();
		void mostrarMenu(int numero, int operaciones);
		
		// Función por referencia:
		int realizarOperacion(int numero, int opcion);
		
		// Declaración de valores:
		int numero = 1;          // El número de iniciación para que se ejecuten las operaciones será 1.
		int operaciones = 0;    
		int opcion = 0;             
    
    mostrarInstruccionesIniciales();  // Se muestran las instrucciones iniciales.
    
    // Bucle del juego, que como indica el enunciado tiene un máximo de 8 operaciones. (En el ejemplo de ejecución pone 20 pero sigo al enunciado)
    while (operaciones < 8) {
        mostrarMenu(numero, operaciones);  // Se muestra el menú con las opciones de operación.
        scanf("%d", &opcion);  // Se escanea la opción del usuario.
        
        // Realizar la operación seleccionada
        numero = realizarOperacion(numero, opcion);
        operaciones++;  // Incrementar el contador de operaciones

        // Y se verifican finalmente las condiciones para la finalización del juego.
        if (numero == 100) {
            printf("\nHas llegado exactamente a 100 en '%d' operaciones. Has ganado el juego.\n", operaciones);
            return 0;  // Se termina el juego si el número es exactamente 100.
        }
        if (numero > 100) {
            printf("\nTe has pasado de 100. Has perdido el juego.\n");
            return 0;  // Se termina el juego si el número supera 100.
        }
    }

    // Si se superaron las 8 operaciones sin ganar
    if (operaciones == 8 && numero != 100) {
        printf("\nHas alcanzado el limite de operaciones y no has alcanzado el numero 100. Has perdido el juego.\n");
    }

    return 0;
}

// Función para mostrar las instrucciones iniciales del juego:
void mostrarInstruccionesIniciales() {
    printf("Debes alcanzar exactamente el valor 100 desde el valor inicial de 1.\n");
    printf("Puedes sumar 5, sumar 3 o multiplicar por 2 en cada movimiento.\n");
    printf("Tienes un maximo de 8 movimientos. Buena suerte!\n");
}

// Función para mostrar el menú de operaciones disponibles:
void mostrarMenu(int numero, int operaciones) {
	
	if (numero > 50) {
        printf("Sugerencia. Estas cerca del 100, intenta usar sumas en lugar de multiplicar.\n");
    }
	
	printf("\nNumero actual es:%d\n", numero);
    printf("Operacion %d:\n", operaciones);
    printf("1. Sumar 5\n");
    printf("2. Sumar 3\n");
    printf("3. Multiplicar por 2\n");
    printf("Elige tu movimiento(1, 2, o 3):");
}
	
// Función para realizar la operación elegida y devolver el resultado:
int realizarOperacion(int numero, int opcion) {
    switch (opcion) {
        case 1:
            return numero + 5;  // En el caso de que el usuario introduzca el número 1 se sumara 3 al número actual.
        case 2:
            return numero + 3;  // En el caso de que el usuario introduzca el número 2 se sumara 5 al número actual
        case 3:
            return numero * 2;  // En el caso de que el usuario introduzca el número 3 se multiplicara por 2 el número actual.
        default:
            printf("\nLa operación no es valida.\n");
            return numero;  // Si el usuario se equivoca de opción se retornara el número sin cambios.
    }
}