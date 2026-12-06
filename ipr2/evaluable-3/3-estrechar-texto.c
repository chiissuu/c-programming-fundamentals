/*#######################################################
#	Programa: Ejercicio3. Alumnos						#
#	Alumno: Jesús León Romero							#
#	Día del examen: 06/05/2025							#
#######################################################*/

/* CORRECCIONES HECHAS DESPUÉS DE LA ENTREGA (para que compile y funcione; la lógica es la misma):
	· La función que lee del fichero estaba escrita como "leelinea..." (con l minúscula) y no coincidía con su prototipo.
	· leeLineaDinamicaFichero ahora devuelve NULL al llegar al final del fichero (antes el bucle de lectura no terminaba nunca).
*/

// {{{ 1 . Instrucciones precompilación:

// 1.1 (0) Librerias , definiciones y estructuras
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAM 100

// 1 . }}}

// {{{ 2 . Variables y funciones para el uso del programa:

char* leeLineaDinamicaFichero(FILE* fd);
void cortar_y_escribir(FILE *out, char *linea, int max_len);

// 2 . }}}

// {{{ 3 . Programa principal (función principal main):

int main(int argc, char *argv[]){

	//
	if(argc < 4){
		fprintf(stderr, "*ERROR* Formato correcto: <%s> <nombre_del_fichero_entrada> <nombre_del_fichero_salida> <numero_de_caracteres_maximo>", argv[0]);	
		return 1;
	}
	
	//
	char *NombreEntrada = argv[1];
	char *NombreSalida = argv[2];
	int caracteresMaximos = atoi(argv[3]);
	
	//
	if (caracteresMaximos <= 0 || caracteresMaximos >= MAX_TAM) {
        fprintf(stderr, "Número inválido de caracteres (1-100).\n");
        return 1;
    }
	
	//
	FILE *in = fopen(NombreEntrada, "r"); // leemos el archivo de entrada
    FILE *out = fopen(NombreSalida, "w"); // creamos el archuvo de salida

	//
    if ((in == NULL ) || (out == NULL )) {
        perror("Error al abrir archivos");
        return 1;
    }
	
	//
	char *linea;
	while ((linea = leeLineaDinamicaFichero(in)) != NULL) {
		cortar_y_escribir(out, linea, caracteresMaximos);
		free(linea);  // Liberar memoria después de usarla
	}
	
	//
	fclose(in);
    fclose(out);

	return 0;
}
// 3 . }}}

// {{{ 4 . Desarrollo de funciones propias:

// Función que sirve para leer una cadena de un ficherod e texto de forma dinámica: 
char* leeLineaDinamicaFichero(FILE* fd){
    int i = 0;
    int newChar; // int para poder distinguir EOF
    int tam = MAX_TAM;
    char* cadena = (char*) malloc(sizeof(char) * tam);

	if (cadena == NULL) {
		fprintf(stderr, "Error de memoria al leer la linea\n");
		return NULL;
	}
	
    while((newChar = fgetc(fd)) != '\n'&& (newChar !=EOF)){
        cadena[i] = newChar;
        i++;
		
        if(i == tam){ //Si i es igual al tamaño reasigna el tamaño
            tam+= MAX_TAM;
            cadena = (char*) realloc(cadena, sizeof(char)*tam);
        }
    }

    if (newChar == EOF && i == 0) { // Fin del fichero sin nada leído: se avisa con NULL
        free(cadena);
        return NULL;
    }

    cadena[i] = '\0';
	
    return cadena;
}

// Funcion que corta la linea y la escribe en el fichero de salida
void cortar_y_escribir(FILE *out, char *linea, int max_len) {

    while ((int)strlen(linea) > max_len) { // Mientras que la longitud de la linea sea myor a la de la longiyud maxima, se repite el bucle que separa.
        int hay_corte_palabra = 0;

        // Verificamos si se corta una palabra
        if (linea[max_len] != ' ' && linea[max_len - 1] != ' ') {
            hay_corte_palabra = 1;
        }

        // Usamos strncpy para copiar solo la parte deseada
        char temp[max_len + 1];
        if (hay_corte_palabra) {
            strncpy(temp, linea, max_len - 1);
            temp[max_len - 1] = '\0';
            fprintf(out, "%s-\n", temp);
            linea += max_len - 1;
        } else {
            strncpy(temp, linea, max_len);
            temp[max_len] = '\0';
            fprintf(out, "%s\n", temp);
            linea += max_len;
        }

        // Eliminamos espacio inicial en la nueva línea si existe
		if (linea[0] == ' ') {
			// Avanzamos el puntero para omitir el espacio inicial
			linea++;
		}    
	}

    // Escribimos el resto 
    if (*linea) {
        fprintf(out, "%s\n", linea);
    }
}
