/* Enunciado:
El objetivo de este ejercicio es crear un programa que calcule la potencia de un número entero
elevado a un exponente entero positivo. El programa debe solicitar al usuario un número base
y un exponente, y mostrar el resultado solo si el exponente es positivo.
Normas:
1. La función calcular_potencia debe realizar la validación del exponente para
asegurarse de que sea positivo.
2. Si el exponente es positivo, calcular_potencia realiza el cálculo de la potencia y
retornar 1 para indicar que la operación fue exitosa. El resultado debe almacenarse en
el puntero *resultado.
3. Si el exponente no es positivo, calcular_potencia debe retornar 0.
4. La función principal deberá mostrar el resultado o un mensaje de error en función del
valor retornado por calcular_potencia.
Condiciones:
1. Si el cálculo se realiza correctamente, el programa debe mostrar el resultado de la
potencia.
2. Si el exponente es menor o igual a 0, el programa debe mostrar un mensaje de error:
"Error: el exponente debe ser positivo”.
*/

/*Programa: Ejercicio C. Calculadora de Potencia con Validación de Exponente
Autor: Jesús León Romero Atienza
Fecha: 16/11/2024
*/

// Directivas de procesador:
#include <stdio.h>
#include <stdlib.h> // Para utilizar "rand y srand".
#include <unistd.h> // Para utilizar "getpid".


// Función principal main:
int main() {
	
	// Directivas globales:
	
		// Declaración de valores:
		int base = 0;
		int exponente = 0; 
		int resultado = 0;
	
		// Función por referencia:
		int calcular_potencia(int base, int exponente, int *resultado);

    // Solicitamos al usuario la base y el exponente.
    printf("\nIngrese la base: ");
    scanf("%d", &base);

    printf("\nIngrese el exponente: ");
    scanf("%d", &exponente);



    // Llamar a la función para calcular la potencia. Como nos dice el anunciado la función va a devolver este caso un 1 (if) y si no 0 que ejecutare el else.
    if (calcular_potencia(base, exponente, &resultado)) {
        // Si el exponente es correcto, mostramos el resultado:
        printf("\nResultado: %d\n", resultado);
    } else {
        // Si el exponente no es válido, mostramos el mensaje de error:
        printf("\nError: el exponente debe ser positivo.\n");
    }


    return 0;
}

// Función que calcula la potencia. IMPORTANTE:
// Devuelve 1 si el cálculo se realiza correctamente (exponente positivo y mayor a 0).
// Devuelve 0 si el exponente no es positivo o es 0.

int calcular_potencia(int base, int exponente, int *resultado) {
    // Se comprueba si el exponente es positivo, sino se devuelve un 1.
    if (exponente <= 0) {
        return 0;  // Exponente no válido, devuelve 0
    }

    // Ahora calcularemos la potencia con un bucle como nos pide el enunciado. En este caso se usará el bucle "for" ya que sabemos el exponente siendo esto las veces que se va a multiplicar.
    *resultado = 1;  // Primero vamos a iniciar el resultado en 1 para que se pueda multiplicar por el exponente, si fuera 0 saldría 0 todo el rato.
					// También explicar que lleva un puntero ya que este va a ser el reultado que se va a enviar luego al main que se le cambiará con un &.
						//Variables de puntero:
								//Para acceder al contenido "*" --> *resultadosuma
								//Para acceder a la dirección de memoria "&" --> &resultadosuma
								//Para acceder a la dirección de memoria que guarda "(sin nada)" --> resultadosuma
    for (int i = 0; i < exponente; i++) {
        *resultado *= base;  // Multiplicamos la base por sí misma las veces del exponente "*=".
    }

    return 1;  // Exponente correcto, devuelve 1.
}

