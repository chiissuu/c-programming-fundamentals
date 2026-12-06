/* Nombre programa: Ejercicio E. Descomposición de un Número Entero de 32 Bits en Partes de 8 Bits - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

/*
Asignar 8 al parámetro positions, si se desean mostrar los 8
bits menos significativos (primeros). Asignar 32 si se desea ver
el número de 32 bits completo.
*/

//Directivas de preprocesador
#include <stdio.h>

//Función proporcionada:
void printBinary(int number, int positions) {
// Assuming a 32-bit integer
unsigned int mask = 1 << (positions -1); 
// Start with the leftmost bit
int i = 0;
while(i < positions){
// Print '1' or '0' based on the current bit
if (number & mask) {
printf("1");
} else {
printf("0");
}
// Shift the mask to the right by one bit
mask >>= 1;
i++;
}
printf("\n");
}

//Declaraciones globales
int numero;
int parte1;
int parte2;
int parte3;
int parte4;

//Función principal main
int main (){
	
	//En primer lugar, solicitamos al usuario que nos introduzca un número de 32 bits.
	printf("\nIntroduceme un numero de 32 bits a continuacion:\n");
	scanf("%i", &numero);
	
	//Ahora, separaremos los numeros en partes de 8 bits con la funcion que se nos pide "AND" o &.
	//Para ello, vamos a darle el valor a cada parte de un numero de 32 bits que se divide en 4 de 8 bits.
	//Después, con el número de 32 bits que se ha introducido, desplazaremos con >> a las posiciones de la parte que queremos. Por ejemplo en la primera parte estamos desplazando los bits del 31 al 24 a las primeras posiciones.
	//Por último, utilizaremos la funcion "AND, &" con la máscara de de 8 bits "0xFF" para que solo los bits que hemos deplazado a las primeras posicones se mantengan y anule las demás posicones.
    parte1 = (numero >> 24) & 0xFF; // Bits 31-24
    parte2 = (numero >> 16) & 0xFF; // Bits 23-16
    parte3 = (numero >> 8) & 0xFF;  // Bits 15-8
    parte4 = (numero >> 0) & 0xFF;  // Bits 7-0
	
	//Finalmente, imprimimos cada parte en binario con la función proporcionada "printBinary" indicando después cada parte y la cantidad de bits.
    printf("\nParte 1: (bits del 31 al 24): \n");
    printBinary(parte1, 8);
    
    printf("\nParte 2: (bits del 23 al 16): \n");
    printBinary(parte2, 8);
    
    printf("\nParte 3: (bits del 15 al 8): \n");
    printBinary(parte3, 8);
    
    printf("\nParte 4: (bits del 7 al 0): \n");
    printBinary(parte4, 8);

	return 0;
}