/* Enunciado:
Realiza un programa que utilice una función recursiva para sumar los dígitos de posición impar
(contando como posición 1 el dígito menos significativo) de un número entero.
El programa debe funcionar tanto para números positivos como negativos.
*/

/*Programa: Ejercicio D Suma recursiva de los dígitos impares
Autor: Jesús León Romero Atienza
Fecha: 16/11/2024
*/

// Directivas de procesador:
#include <stdio.h>

// Función principal main:
int main() {
	
	// Directivas globales:
		// Declaración de valores:
		int num = 0;
	
		// Función por referencia (recursiva):
		int sumaDigitosImpares(int num);
	
	
	 // El usuario nos introduce su número positivo o negativo.
	printf("\nIntroduce un numero entero positivo o negativo:\n");
	scanf("%d", &num);
	
	// Llamamos a la función que nos ha devuelto el resultado de la suma de todos los números del número introducido por el ususario excluyendo tanto pares como el 0.
    int resultado = sumaDigitosImpares(num);

    // Imprimimos el resultado final.
    printf("\nLa suma de los digitos en posiciones impares es de: %d\n", resultado);

	return 0;
}

// Función recursiva para sumar los numeros del numero introducido por el usuario descartando los impares y el 0. 
// Esta se repite todo el rato por ello no es necesario el uso de bucles for, while... Y se para hasta que el numero llegue a 0 después de todos los procedimientos.
int sumaDigitosImpares(int num) {
	
    // CONVERTIR A POSITIVO SI ES NEGATIVO.
    if (num < 0) {
        num = -num;
    }

    // Condición base del anunciado que nos indica que si el número es 0, la suma es 0.
    if (num == 0) {
        return 0;
    }

    // Variable para almacenar el último dígito del número introducido.
    int ultimoDigito = 0;

    // Se extrae el último número del número introducido.
    ultimoDigito = num % 10;

    // Descartar el siguiente dígito que esta en la posición PAR.
    num = num / 100;

    // Sumar el último dígito al resultado de la llamada recursiva anterior para asi obtener la suma completa.
    return ultimoDigito + sumaDigitosImpares(num);
}
