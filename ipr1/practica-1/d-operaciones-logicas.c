/* Nombre programa: Ejercicio D. Operaciones artitméticas, lógicas y relacionadas - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

//Directivas de preprocesador
#include <stdio.h>

//Declaraciones globales
int numeroe1 = 0;
int numeroe2 = 0;

//Función principal main
int main (){
	
	//Primero le pedimos al usuario que nos declare los dos números enteros pedidos por el ejercicio.
	printf ("\nIngresa un numero entero:\n");
	scanf ("%i", &numeroe1);

	printf ("\nIngresa otro numero entero:\n");
	scanf ("%i", &numeroe2);
	
	
	// Ahora simplemente empezamos a proponer y verificar todas las proposiciones del ejercicio. Diciendole al usuario si son verdad o no. Todo ello con la función "if".
	if (numeroe1 >= numeroe2){
		printf("\nEl primer numero es mayor o igual que el segundo numero: SI\n");
	} else {
		printf("\nEl primer numero es mayor o igual que el segundo numero: NO\n");
	}

	if (numeroe1 < 100 && numeroe2 > 50){
		printf("\nEl primer numero es menor que 100 y el segundo numero es mayor a 50: SI\n");
	} else {
		printf("\nEl primer numero es menor que 100 y el segundo numero es mayor a 50: NO\n");
	}

	// Para verificar si un número s par se va a utilizar siempre el % 2 ya que con ello estamos dividiendo el número por dos. Esta operación si es un número par nos va a dar siempre 0, y si no es par nos va a dar un resto que es diferente a 0. Por ello a si se verifica esta condición. 
	if ((numeroe1 == 0 || numeroe2 == 0) || (numeroe1 % 2 == 0 && numeroe2 % 2 == 0)){
	printf("\nUno de los numeros es 0 o ambos son pares: SI\n");
	} else {
		printf("\nUno de los numeros es 0 o ambos son pares: NO\n");
	}
	
	if (numeroe1 != numeroe2){
		printf("\nLos dos numeros son diferentes: SI\n");
	} else {
		printf("\nLos dos numeros son diferentes: SI\n");
	}
	
	if (numeroe1 % 2 == 0 && numeroe2 % 2 == 0){
		printf("\nLos dos numeros son pares: SI\n");
	} else {
		printf("\nLos dos numeros son pares: NO\n");
	}
return 0;
}