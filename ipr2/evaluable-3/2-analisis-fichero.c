/*#######################################################
#	Programa: Ejercicio3. Alumnos						#
#	Alumno: Jesús León Romero							#
#	Día del examen: 06/05/2025							#
#######################################################*/

// Durante el desarollo de este programa pensaba que el uso de la libreria string.h estaba prohibido por lo que tuve que hacer
// las funciones directamnete de raiz.


// Los (numero) que encuentres en el programa es en el orden de desarollo que he seguido para el porcedimiento del programa.
// Esto me sirve para en el examen tener una mayor eficiencia antes practicada.

/* CORRECCIONES HECHAS DESPUÉS DE LA ENTREGA (para que compile y funcione; la lógica es la misma):
	· La función que lee del fichero estaba escrita como "leelinea..." (con l minúscula) y no coincidía con su prototipo.
	· leeLineaDinamicaFichero ahora devuelve NULL al llegar al final del fichero (antes el bucle de lectura no terminaba nunca).
	· La memoria de los números de línea se liberaba ANTES de escribir el resultado y el .out salía con números basura; ahora se libera después.
	· examinaLinea no contaba la última palabra de cada línea (solo cerraba palabra con espacio o salto de línea); ahora también al llegar a '\0'.
	· escribirResultado no cerraba el fichero de salida; se añade fclose.
*/

// {{{ 1 . Instrucciones precompilación:

// 1.1 (0) Librerias, definiciones y estructuras
#include <stdio.h> // Libreria estandar del lenguaje de programación C con sus funciones principales, printf();, scanf();, etc.
#include <stdlib.h> // Libreria necesaria para la reserva de memoria.

#define MAX_TAM 100

//(3)
// Estructura que almacena toda la información de las palabras
typedef struct {
    char *palabra;
    int ocurrencias;
    int *lineas;
    int numLineas;
    int capacidadLineas;
} palabraInfo_t;

// Estructura que almacena el número de palabras y la información ya recogida de las palabras.
typedef struct {
    palabraInfo_t *palabras;
    int numPalabras;
} listaPalabras_t;

// 1 . }}}

// {{{ 2 . Variables y funciones para el uso del programa:

char* leeLineaDinamicaFichero(FILE* fd);
void examinaLinea(char *linea, int numLinea, listaPalabras_t *lista);
void escribirResultado(listaPalabras_t lista, char *nombreFichOrigen); 
char *construirNombreSalida(char *nombreEntrada);
int CompararCadena(char *cadena1, char *cadena2);

// 2 . }}}

// {{{ 3 . Programa principal (función principal main):

int main(int argc, char *argv[]){

	// (1)ERROR(no hay 3 argumentos): Si se han introducido menos de 3 argumentos, salta un mensaje de error, enviando stderr.
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <archivo.txt> <palabras a buscar>\n", argv[0]);
        return 1;
    }
	
	// (2)ERROR(no existe o no esta bien puesto el archivo): Si no se ha encontrado el archivo, salta un mensaje de error, enviando stderr.
    FILE *fd = fopen(argv[1], "r");
    if (fd == NULL) {
        fprintf(stderr, "ERROR: No se pudo abrir el archivo %s\n", argv[1]);
        return 1;
    }

	//(4)
    listaPalabras_t lista; // Le ponemos el nombre de la estructura comomlista en el main.
    lista.numPalabras = argc - 2; // El número de palabras a encontrar va a ser los argumentos escritos quitando los dos primeros, el ejecutable y el archivo.
	lista.palabras = (palabraInfo_t *)malloc(lista.numPalabras * sizeof(palabraInfo_t)); // Memoria para las palabras.

	//(5)Inicilizar cada elemento de la estructura lista.palabras
	for (int i = 0; i < lista.numPalabras; i++) {
		lista.palabras[i].palabra = argv[i + 2]; // Empieza por el segundo argumento el conteo de palabras y recorre y guarda todas las palabras a buscar.
		lista.palabras[i].ocurrencias = 0; // De momento se inicializa el contador de ocurrencias.
		lista.palabras[i].lineas = malloc(10 * sizeof(int)); // Se reserva memoria para hasta 10 nuemros de líneas donde puede estar la palabra
		lista.palabras[i].numLineas = 0; // Se inicializa de momento el número de líneas donde se encuentra la palabra a 0.
		lista.palabras[i].capacidadLineas = 10; // Guarda la capacidad de memoria que tienen las lienas actuzalmente, sirve para un futuro realloc.
	}

	
	//(7)
	int numLinea = 1;
    char *linea;
    while ((linea = leeLineaDinamicaFichero(fd)) != NULL) { // Se leen todas las lineas del archivo hasta que encuentre NULL, deonde no hay nada.
        examinaLinea(linea, numLinea++, &lista); // Función que va examinar acda liena actualizando los datos de la estructura
        free(linea); // Se libera la memoria que hemos utilizado para las lineas
    }
	

	//(6)
	fclose(fd);

	//(10)
	escribirResultado(lista, argv[1]);

    // Liberamos la memoria de las lineas para las que hemos guardado memoria (después de escribir el resultado).
    for (int i = 0; i < lista.numPalabras; i++) {
        free(lista.palabras[i].lineas);
    }

	// Liberamos la memoria de la estructura que almacena toda la información de las palabras.
    free(lista.palabras); // Liberamos la memoria de las palabras.

	return 0;
}

// 3 . }}}

	
// {{{ 4 . Desarrollo de funciones propias:
	
	
	//(8)
	// {{{ 4.1 Función que sirve para leer una cadena de un ficherod e texto de forma dinámica:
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
	
	
	//(9)
	//  4.2 Función que sirve examinar una linea y tener todos los datos encesarios de la estructura actualizados: 
		void examinaLinea(char *linea, int numLinea, listaPalabras_t *lista) {
			char palabraExtraida[100];
			int indiceLinea = 0;
			int indicePalabra = 0;
			char caracter = linea[indiceLinea]; // se iguala el caracter a la lectura de las lienas anteriroes, aumentando el indicie y cambiando de liena al final de cada lectura
			
		
			while (1) { // Se recorre la línea entera; el '\0' final también cierra la última palabra.
				if (caracter != ' ' && caracter != '\n' && caracter != '\0') { // Se se haya un espacio o un \n se ha acabado la palabra
					// Acumulamos el carácter en la palabra actual
					palabraExtraida[indicePalabra++] = caracter;
				} else if (indicePalabra > 0) {
					// Terminamos la palabra
					palabraExtraida[indicePalabra] = '\0';

					// Comprobamos si es una de las palabras buscadas
					for (int i = 0; i < lista->numPalabras; i++) {
						if (CompararCadena(lista->palabras[i].palabra, palabraExtraida) == 0) { // Se comparan todas las palabras almacenadas con la extraida recinetemente
							lista->palabras[i].ocurrencias++;							// Si estas son iguales,, se suma una ocurrencia de esa palabra.

							// Se aumentar capacidad si se excede del espacio piesto en un principio
							if (lista->palabras[i].numLineas >= lista->palabras[i].capacidadLineas) {
								lista->palabras[i].capacidadLineas += 10;
								int *tmp = realloc(lista->palabras[i].lineas, lista->palabras[i].capacidadLineas * sizeof(int));
								if (tmp == NULL) {
									fprintf(stderr, "Error de memoria al redimensionar lineas\n");
									return;
									}
								lista->palabras[i].lineas = tmp;							
								}

							// Añadimos la línea actual. Se añade la linea en la que aparece esa palabra ESPECIFICA
							lista->palabras[i].lineas[lista->palabras[i].numLineas++] = numLinea;
						}
					}

					// Se reinicia el índice para la próxima palabra
					indicePalabra = 0;
				}
				if (caracter == '\0') break; // Fin de la línea
				// Y por último pasamos a la siguiente linea repitiendo el bucle
				caracter = linea[++indiceLinea];
				// No se utiliza el rewind ya que se lee solo una vez
			}
		}
	

	
	//(11)
	// 4.3 Función que sirve para escribir los resultados del programa en el fichero de salida creado.
		void escribirResultado(listaPalabras_t lista, char *nombreFichOrigen) {
			char *salida = construirNombreSalida(nombreFichOrigen); // Se convoca al nombre de la funcion que va a crear el nombre del archivo de salida
			if (salida == NULL) return;
			FILE *fd = fopen(salida, "w"); // Se crea con w el archivo con el nombre anterior.
			
			// ERROR(No se puede crear el archivo): Si no se ha encontrado el archivo, salta un mensaje de error, enviando stderr.
			if (fd == NULL) {
				fprintf(stderr, "No se pudo crear el archivo.\n");
				return; //estamos en un void
			}

			// Mediante este bucle for, vamos a insertar toda la infromacion anteriormente recogida en el documento.
			for (int i = 0; i < lista.numPalabras; i++) {
				fprintf(fd, "%s. Numero de ocurrencias: %d. Lineas: ", lista.palabras[i].palabra, lista.palabras[i].ocurrencias);
				for (int j = 0; j < lista.palabras[i].numLineas; j++) {
					fprintf(fd, "%d ", lista.palabras[i].lineas[j]);
				}
				fprintf(fd, "\n");
			}
			
			fclose(fd);
			free(salida); // Se libera la memoria de la salida
		}
	
	//(12)
	// 4.4 Funcion que construye el nombre del archivo de salida
		char *construirNombreSalida(char *nombreEntrada) {
			int len = 0;
			int punto = -1;

			// Recorremos el nombre para obtener la longitud y la posición del último punto
			while (nombreEntrada[len] != '\0') {
				if (nombreEntrada[len] == '.') {
					punto = len;
				}
				len++;
			}

			// ERROR, MAL REDACTADO
			if (punto == -1) {
				fprintf(stderr, "La sintexis del archivo de salida no esta escrita correctamnete.\n");
				return NULL; //estamos en un char
			}
			
			int baseLen = punto;

			// ".out" = 4 + 1 para '\0'
			char *salida = (char *)malloc(baseLen + 5);
			
			// ERROR DE MEMORIA
			if (salida == NULL){
				fprintf(stderr, "La sintexis del archivo de salida no esta escrita correctamnete.\n");
				return NULL; //estamos en un char
			} 
			

			// Copiar la parte antes del punto
			for (int i = 0; i < baseLen; i++) {
				salida[i] = nombreEntrada[i];
			}

			// Añadir ".out"
			salida[baseLen + 0] = '.';
			salida[baseLen + 1] = 'o';
			salida[baseLen + 2] = 'u';
			salida[baseLen + 3] = 't';
			salida[baseLen + 4] = '\0';

			return salida;
		}
		
		//
		//(9.5)
		int CompararCadena(char *cadena1, char *cadena2){
			int longCadena1 = 0;
			int longCadena2 = 0;
			
			while (cadena1[longCadena1] != '\0') {
				longCadena1++;
			}
			
			while (cadena2[longCadena2] != '\0'){
				longCadena2++;
			}
			
			if(longCadena1 != longCadena2){
				return 1;
			}
			
			for (int i = 0 ; i < longCadena1 ; i++){
				if (cadena1[i] != cadena2[i]){
					return 1;
				}
			}
			return 0;
		}