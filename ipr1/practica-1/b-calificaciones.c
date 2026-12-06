/* Nombre programa: Ejercicio B. Calificaciones alumnos - Ejercicios Evaluables 1 
Autor:Jesús León Romero Atienza
Fecha: 21-10-2024 */

//Directivas de preprocesador
#include <stdio.h>

//Declaraciones globales, en este caso poenmos floats ya que se va a trabajar con porcentajes y decimales.
float nota1 = 0;
float nota2 = 0;
float nota3 = 0;
float notaef = 0;
float asistencia = 0;
float pruebas = 0;
float notatotal = 0;
float asistenciapuntos = 0;

//Funcion principal main
int main (){
	
	//En primer lugar, vamos a pedirle al usuario todas las notas que ha obtenido.
	printf("\nHola, vamos a verificar si has aprobado tu asignatura.\n A continuacion introduce la nota de tu primera prueba:\n");
	scanf("%f", &nota1);
	while(getchar() != '\n');
	
	printf("\nIntroduce ahora tu nota de tu segunda prueba:\n");
	scanf("%f", &nota2);
	while(getchar() != '\n');
	
	printf("\nIntroduce ahora tu nota de tu tercera prueba:\n");
	scanf("%f", &nota3);
	while(getchar() != '\n');
	
	printf("\nIntroduce ahora tu nota de tu examen final:\n");
	scanf("%f", &notaef);
	while(getchar() != '\n');
	
	//Esta parte me llevo un poco de tiempo, ya que no sabía el como expresar el % en el prinf (que es con dos %, %%).
	printf("\nIntroduce finalmente tu %% de la asistencia de clase:\n");
	scanf("%f", &asistencia);
	while(getchar() != '\n');
	
	//Al terminar el programa me pareció intersante añadir una función que hicera que no te puedas pasar del intervalo de la nota del 1 al 10.
	if ((nota1 < 0 || nota1 > 10) || (nota2 < 0 || nota2 > 10) || (nota3 < 0 || nota3 > 10) || (notaef < 0 || notaef > 10)){
		printf("\nLa nota debe estar en el intervalo del 0 al 10.\n");
		return 0;
	}
	
	//Ahora lo mismo pero con la asistencia del 0 al 100.
	if (asistencia < 0 || asistencia > 100){
		printf("\nLa asistencia debe estar en el intervalo del 0 al 100\n");
		return 0;
	}
	
	//Ahora se calculan los porcentajes de las notas de las pruebas, la asistencia en puntos y más tarde la nota total de la asignatura. 
	asistenciapuntos = asistencia / 100;
	pruebas = (nota1 * 0.2) + (nota2 * 0.4) + (nota3 * 0.4);
	notatotal = (pruebas * 0.4) + (notaef * 0.55) + (asistenciapuntos * 0.05);
	
	//Por último, se definen las condiciones de los criterios impuestos para aprobar la asignatura y luego se imprimen todas sus notas al usuario. Finalmente indicándole si este ha aprobado o si ha suspendido.
	if (notaef >= 4 && pruebas >= 5 && notatotal >= 5 && asistenciapuntos > 0.8){
		printf("\nTu nota de la primera prueba es de: %.2f\n", nota1);
		printf("\nTu nota de la segunda prueba es de: %.2f\n", nota2);
		printf("\nTu nota de la tercera prueba es de: %.2f\n", nota3);
		printf("\nTu nota de la prueba final es de: %.2f\n", notaef);
		printf("\nTu nota de asistencia es de: %.2f\n", asistenciapuntos);
		printf("\nTu media total de la asigantura es de: %.2f\n", notatotal); // Me parecia interesante poner tambien una funcion que te enseñara tu media final de la asignatura.
		printf("\nPor lo tanto, el alumno ha aprobado.\n");
	} else {
		printf("\nTu nota de la primera prueba es de: %.2f\n", nota1);
		printf("\nTu nota de la segunda prueba es de: %.2f\n", nota2);
		printf("\nTu nota de la tercera prueba es de: %.2f\n", nota3);
		printf("\nTu nota de la prueba final es de: %.2f\n", notaef);
		printf("\nTu nota de asistencia es de: %.2f\n", asistenciapuntos);
		printf("\nTu media total de la asigantura es de: %.2f\n", notatotal);
		printf("\nPor lo tanto, el alumno ha suspendido, lo siento mucho...\n");
	}
	return 0;
}