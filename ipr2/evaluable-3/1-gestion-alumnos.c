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
	· La lista de alumnos y su cantidad pasan a ser variables globales, porque las usan todas las funciones (antes solo existían dentro del main).
	· El bucle del menú comprobaba "opcion", que no existía; ahora se lee la opción en un int y se compara con SALIR.
	· La función que lee del fichero estaba escrita como "leelinea..." (con l minúscula) y no coincidía con su prototipo.
	· leeLineaDinamicaFichero ahora devuelve NULL al llegar al final del fichero (antes el bucle de carga no terminaba nunca).
	· Al cargar del fichero se reserva memoria para el nombre y el apellido antes de copiarlos.
	· leeLineaDinamica ampliaba mal la memoria (realloc a 2 bytes); ahora la amplía de MAX_TAM en MAX_TAM.
	· CompararCadena devuelve 0 cuando las cadenas son iguales, así que la búsqueda ahora comprueba "== 0".
*/

// {{{ 1 . Instrucciones precompilación:

// 1.1 (0) Librerias, definiciones y estructuras
#include <stdio.h>
#include <stdlib.h>

#define MAX_NOMBRE 30
#define MAX_TAM 100
#define ARCHIVO "alumnos.txt"


typedef struct{
	char *nombre; 
	char *apellido;
	int edad;
	int estado; // 1 guardado ; 0 no guardado
} alumno_t;

typedef enum{
	LISTAR = 1,
	ANIADIR,
	GUARDAR,
	BUSCAR,
	SALIR
} menu_e;

// 1 . }}}


// {{{ 2 . Variables y funciones para el uso del programa:

int cantidad = 0;        // Contador de alumnos
alumno_t *lista = NULL;  // Puntero a array de alumnos

void menu();
void limpiarbuffer();
void listarAlumnos();
void cargarAlumnos(alumno_t **lista, int *cantidad);
void anadirAlumno();
void guardarAlumnos();
void buscarAlumno();
int CompararCadena(char *cadena1, char *cadena2);
char* leeLineaDinamica ();
char* leeLineaDinamicaFichero(FILE* fd);


// 2 . }}}

// {{{ 3 . Programa principal (función principal main):

int main (){

	cargarAlumnos(&lista, &cantidad);
	
	menu();

return 0;
}

// 3 . }}}

// {{{ 4 . Desarrollo de funciones propias:

//Función para imprimir un menu mediante una enumeracion (1)
void menu(){
	
	int opcion; // Se lee en un int y se compara con los valores de la enumeración menu_e

	do{
		printf("---MENU DE SELECCION---\n");
		printf("1. Listar alumnos \n");
		printf("2. Aniadir alumnos \n");
		printf("3. Guardar alumno \n");
		printf("4. Buscar alumno \n");
		printf("5. Salir del programa \n");
		printf("Introduce tu eleccion: ");
		printf("\n");
		scanf("%d", &opcion);
		limpiarbuffer();

		switch(opcion){
			
			case LISTAR:
			listarAlumnos();
			break;
			
			case ANIADIR:
			anadirAlumno();
			break;
			
			case GUARDAR:
			guardarAlumnos();
			break;
			
			case BUSCAR:
			buscarAlumno();
			break;
			
			case SALIR:
			printf("Saliendo del programa...\n");
			break;
			
			default:
			printf("Opcion no valida prueba de nuevo\n");
			break;
		}
	} while (opcion != SALIR);
}

// Función auxiliar para limpiar el buffer
void limpiarbuffer(){
	while(getchar() != '\n');
}

//Función para cargar a los alumnos del fichero ya almacenados previamente en el fichero en la estructura del porgrama(2)
void cargarAlumnos(alumno_t **lista, int *cantidad) {
	
	// Leemos el archivo r, y si este no esta creado pues lo creamos w
    FILE* fd = fopen(ARCHIVO, "r");
    if (fd == NULL) {
        fd = fopen(ARCHIVO, "w");
        if (fd == NULL) {
            printf("No se pudo crear el archivo.\n");
            return; // error en un void
        }
        fclose(fd);
        return;
    }

	// Se va a recorrer cada linea del documento linea por linea almacenando los valores existentes en la estructura
    char* linea;
    while ((linea = leeLineaDinamicaFichero(fd)) != NULL) {
        alumno_t alumno;
        int i = 0, j = 0;
        int largo = 0;
        while (linea[largo]) largo++;
        alumno.nombre = (char*) malloc(sizeof(char) * (largo + 1));   // Reservamos memoria antes de copiar
        alumno.apellido = (char*) malloc(sizeof(char) * (largo + 1));
        if (alumno.nombre == NULL || alumno.apellido == NULL) {
            fprintf(stderr, "Error de memoria al cargar alumnos\n");
            free(linea);
            fclose(fd);
            return;
        }

        // --- 1Nombre ---
		while (linea[i] && linea[i] != ':') {
			i++;
		}
		// Saltar ": " (los dos caracteres después de ':')
		if (linea[i] == ':') {
			i++;  // Salta ':'
			if (linea[i] == ' ') i++;  // Salta espacio si lo hay
		}         
		j = 0;
        while (linea[i] && linea[i] != ',') {
            alumno.nombre[j++] = linea[i++]; // Finalmente guardamos el contenido despues del : y de posibles espacios hasta llegar a la ,
        }
        alumno.nombre[j] = '\0'; // Se cierra la cadena de caracteres con \0

        // --- 2Apellido ---
		while (linea[i] && linea[i] != ':') {
			i++;
		}
		// Saltar ": " (los dos caracteres después de ':')
		if (linea[i] == ':') {
			i++;  // Salta ':'
			if (linea[i] == ' ') i++;  // Salta espacio si lo hay
		}  
		
		j = 0;
        while (linea[i] && linea[i] != ',') {
            alumno.apellido[j++] = linea[i++]; // Finalmente guardamos el contenido despues del : y de posibles espacios hasta llegar a la ,
        }
        alumno.apellido[j] = '\0'; // Se cierra la cadena de caracteres con \0

        // --- 3Edad ---
		while (linea[i] && linea[i] != ':') {
			i++;
		}
		// Saltar ": " (los dos caracteres después de ':')
		if (linea[i] == ':') {
			i++;  // Salta ':'
			if (linea[i] == ' ') i++;  // Salta espacio si lo hay
		}         
		
		alumno.edad = 0;
        while (linea[i] >= '0' && linea[i] <= '9') { // EN este caso estamos pasando la cadena leida a entero, como el atoi pero no se puede usar.
            alumno.edad = alumno.edad * 10 + (linea[i] - '0');
            i++;
        }

        alumno.estado = 1; // guardado

        // --- Añadir a la lista dinámica ---
        *lista = realloc(*lista, sizeof(alumno_t) * (*cantidad + 1));
        if (*lista == NULL) {
            fprintf(stderr, "Error al redimensionar la lista de alumnos\n");
            free(linea);
            fclose(fd);
            return;
        }

        (*lista)[*cantidad] = alumno;
        (*cantidad)++; // Sumamos un nuevo alumno a la lista

        free(linea);
    }

    fclose(fd);
}

// Función que lista a los alumnos almacenados en la estructura(3)
void listarAlumnos() {
    if (cantidad == 0) {
        printf("No hay alumnos.\n");
        return;
    }
	
	for (int i = 0; i < cantidad; i++) {
        printf("%d. Nombre:%s, Apellido: %s, Edad:%d \n", i + 1, lista[i].nombre, lista[i].apellido, lista[i].edad);
    }

}

//Función para añadir un alumno a la estructura (4)
	void anadirAlumno() {
		alumno_t nuevo;
		printf("Introduce el nombre: ");
		nuevo.nombre = leeLineaDinamica();

		printf("Introduce el apellido: ");
		nuevo.apellido = leeLineaDinamica();
		
		printf("Introduce la edad: ");
		scanf("%d", &nuevo.edad);
		limpiarbuffer();

		nuevo.estado = 0;
		
		alumno_t* temp = realloc(lista, sizeof(alumno_t) * (cantidad + 1));
		if (temp == NULL) {
			printf("Error al asignar memoria\n");
			return;
		}
		lista = temp;
		lista[cantidad++] = nuevo;

		printf("Alumno añadido en memoria.\n");

	}


	// {{{ ###### 4.1 Función que sirve para leer una cadena de forma dinámica: ######
	char* leeLineaDinamica (){
		
		int i = 0;
		int newChar;
		int tam = MAX_TAM;

		// Se asigna un valor inicial de memoria dinámica a la cadena.
		char* cadena = (char *) malloc (sizeof(char) * MAX_TAM);
		
		if (cadena == NULL) {
			printf("\nError al asignar memoria.\n");
			return NULL;
		}
		
		while((newChar = getchar()) != '\n' && newChar != EOF){
			cadena[i] = newChar;
			i++;
			if (i >= tam){ // Si el iterador es mayor o igual al valor actual de la memoria se añade más.
				tam += MAX_TAM;
				cadena = (char *) realloc(cadena, sizeof(char) * tam);
			}
		}
		
		cadena[i] = '\0';
		return cadena;
		
	}
	
	//Función que busca a los alumnos de la estructura con un indice de estado de 0, no guardado, y los almacena en el fichero (5)
	void guardarAlumnos() {
		
    FILE* fd = fopen(ARCHIVO, "a"); // 
    if (fd == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo para escribir.\n");
        return;
    }

    int guardados = 0;
    for (int i = 0; i < cantidad; i++) {
        if (lista[i].estado == 0) {
            fprintf(fd, "Nombre: %s, Apellido: %s, Edad: %d\n", lista[i].nombre, lista[i].apellido, lista[i].edad);
            lista[i].estado = 1;
            guardados++;
        }
    }
    fclose(fd);
    printf("%d alumnos guardados.\n", guardados);
}

// Función que busca a los alumnos segun su apellido o su nombre(6)
void buscarAlumno() {
    printf("Introduce nombre o apellido a buscar: ");
	char* buscar = leeLineaDinamica();
	
    int encontrados = 0;
	
    for (int i = 0; i < cantidad; i++) {
        if (CompararCadena(lista[i].nombre, buscar) == 0 || CompararCadena(lista[i].apellido, buscar) == 0) {
            printf("Nombre: %s, Apellido: %s, Edad: %d\n", lista[i].nombre, lista[i].apellido, lista[i].edad);
            encontrados = 1;
        }
    }
    if (encontrados == 0) {
        printf("No se encontraron coincidencias.\n");
    }
    free(buscar);
}

// Funcion auxiliar a la anterior para comparar lo introducido con los nombres y a apellidos de la base de datos 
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
		
//  Función que sirve para leer una cadena de un fichero de texto de forma dinámic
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
	
// 4 . }}}
