/* Nombre programa: Ejercicio A. Clave de tres caracteres - CON FOR WHILE Y CADENA - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

/*
¡Hola Sergio!, Este fue el primer modelo que hice de este ejercicio, me lie la cabeza y utilize los "WHILE", "FOR" y "CADENAS [] investigando su funcionamiento"
Por lo que si quieres darle un ojo miralo, pero sino mira el ejecutable "claveFACIL.c" el cual tiene solo lo visto en clase.
*/

//Directivas de preprocesador
#include <stdio.h>

//Declaraciones globales
char ncaracter[6]; // Son 5 caracteres pero le sumamos el /0 o intro al introducir la clave.
int contador1 = 0; 
int mayus = 0;
int minus = 0;
int num = 0;

//Función principal main
int main (){
	printf("\nIntroduceme una clave con las siguientes indicaciones-->\nSu clave debe incluir una letra mayuscula, una minuscula, un numero y deben estar separados por guiones.\nIntroduzcala a continuacion:\n");
	
	//En este while lo que se hace es leer la clave entera de un caracter en uno hasta llegar a 5 caracteres o (que me parecio curioso añadirlo), el getchar que lo que hace es que cuando encuentra un salto de línea para de leer la clave en cuestión
	while (contador1 < 5 && (ncaracter[contador1] = getchar())!='\n'){
		contador1++;
	}
	
	//Se asegura que la cadena de la clave esta terminada
	ncaracter[contador1] = '\0';
	
	//En esta parte del código se esta comprobando una parte de la clave. Si el contador de un número es diferente a 5, o no encuentra un guión en la posición 1 y 3, la clave será incorrecta. Y se termina el programa con un return del main principal.
	if (contador1 != 5 || ncaracter[1] != '-' || ncaracter[3] != '-'){
		printf("La clave es incorrecta.");
		return 0;
	}
	
	//Ahora verificaremos al otra parte del código. Ahora hay que verificar cada caracter y para ello utilizaremos un for.
	//Este for funciona de esta manera. En primer lugar establecemos la inicialización, en la que se establece la varibale "iterador" que se va a utilizar como herramienta para la verificación de la clave. En segundo lugar la condición, que dice que este bucle se inicia si la clave es menor a 5. Y finalmente el incremento que aumenta en 1 pasando por todas las posiciones de la clave.
	for(int iterador = 0; iterador < 5; iterador++){
		if (iterador != 1 && iterador != 3){ //Se ignoran los dos guiones
			if (ncaracter[iterador] >= 'A' && ncaracter[iterador] <= 'Z'){
				mayus = 1;
				//Se ha comprobado si hay una letra mayúscula en la clave.
			}
			else if (ncaracter[iterador] >= 'a' && ncaracter[iterador] <= 'z'){
				minus = 1;
				//Se ha comprobado si hay una letra minúscula en la clave.
			}
			else if (ncaracter[iterador] >= '0' && ncaracter[iterador] <= '9'){
				num = 1;
				//Se ha comprobado si hay un numero en la clave.
			}
		}
	}
	
	//Por último, comprobamos si la clave es válida:
	if(mayus && minus && num) {
		printf("La clave es correcta.");
	} else {
		printf ("La clave es incorrecta.");
	}
	
	return 0;
}