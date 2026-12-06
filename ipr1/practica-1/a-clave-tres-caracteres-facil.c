/* Nombre programa: Ejercicio A. Clave de tres caracteres - FACIL - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

//Directivas de preprocesador
#include <stdio.h>

//Declaraciones globales
char caracter1;
char caracter2;
char caracter3;

int EMinus = 0;
int EMayus = 0;
int ENum = 0;

//Función principal main
int main (){
	
	//En primer lugar, le solicitamos al usuario que nos introduzca una clave con las indicaciones del ejercicio.(letra mayuscula, minuscula y numero separado por guiones)
	printf("\nIntroduceme una clave con las siguientes indicaciones-->\nSu clave debe incluir una letra mayuscula, una minuscula, un numero y deben estar separados por guiones.\nIntroduzcala a continuacion:\n");
	scanf("%c-%c-%c", &caracter1, &caracter2, &caracter3);
	
	//Después de escanear los tres elementos, vamos a verificar con la función "if" si estos carácteres estan entre las indicaciones que nos dice el ejercicio.
	//Empezando en primer lugar con el primer carácter.
	if (caracter1 >= 'a' && caracter1 <= 'z'){
		EMinus = 1;
	} else if (caracter1 >= 'A' && caracter1 <= 'Z'){
		EMayus = 1;
	} else if (caracter1 >= '0' && caracter1 <= '9'){
		ENum = 1;
	}
	
	//Siguiendo por el segundo carácter.
	if (caracter2 >= 'a' && caracter2 <= 'z'){
		EMinus = 1;
	} else if (caracter2 >= 'A' && caracter2 <= 'Z'){
		EMayus = 1;
	} else if (caracter2 >= '0' && caracter2 <= '9'){
		ENum = 1;
	}
	
	//Y finalmente verificando el tercer carácter.
	if (caracter3 >= 'a' && caracter3<= 'z'){
		EMinus = 1;
	} else if (caracter3 >= 'A' && caracter3<= 'Z'){
		EMayus = 1;
	} else if (caracter3>= '0' && caracter3 <= '9'){
		ENum = 1;
	}
	
	//De esta forma, si los caracteres estan en las indicaciones en enviara un "1" a la variable correspondiente si existe.
	//Consiguiendo de esta forma que recoja los tres carácteres. 
	//Esto se hace con una última condición "if" que verifica que las tres variables hayan recibido un "1" imprimiendo en la consola si su clave es correcta o si es incorrecta.
	if(EMinus == 1 && EMayus == 1 && ENum == 1){
	printf("La clave es correcta.");
	} else {
	printf("La clave es incorrecta.");
	}
}