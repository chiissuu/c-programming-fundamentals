/* Nombre programa: Ejercicio C. Entero de tres cifras - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

//Directivas de preprocesador
#include <stdio.h>

//Declaraciones globales
int numero = 0;

//Funcion principal main
int main (){
	
	//Se solicita el número 
	printf("\nIntroduzca un numero entero positivo de tres cifras:\n");
	scanf("%i", &numero);

	//Declaraciones después de saber el valor del numero
	int centena = numero / 100; //Se divide entre 100 para que nos de el dígito de la centena.
	int decena = (numero / 10) %10; //En este caso, tuve que investigar y lo que se hace es dividir primero entre 10 para dejarnos dos dígitos y más tarde con el "%10" se obtiene el último número de un número entero, resultando finalmente en la decena.
	int unidad = numero %10; //Ahora con lo aprendido, se halla la unidad del número diractamente ya que es la última de la cadena.

	//Como en el programa anterior, se comprueba que el número introducido este dentro del intervalo de lo que nos pide el ejercicio.
	if(numero < 100 || numero > 999){
		printf("\nEl numero debe tener tres cifras.\n");
		return 0;
	}
	
	//A continuación, con la función if comprobaremos cada una de las posibilidades propuestas por el ejercicio:
	if (centena == decena && decena == unidad) {
		printf("\nEl numero tiene tres digitos que son iguales\n");
	} else if (centena == decena || centena == unidad || decena == unidad){ 
		printf("\nEl numero tiene dos digitos que son iguales\n");
	} else {
		printf("\nEl numero no tiene ningun digito repetido\n");
	}
	return 0;
}