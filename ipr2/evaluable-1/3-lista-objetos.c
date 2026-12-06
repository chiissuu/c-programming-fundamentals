

/*###############################################
# Programa: Ejercicio3: Lista de objetos	    #
# Autor: Jesús León Romero Atienza              #
# Fecha: 01/03/2025                             #
###############################################*/


// ###### 1. Instrucciones de precompilación: ######

	// 1.1 Bibliotecas
	#include <stdio.h>
	#include <stdlib.h> // Librerias para pasar cadenas a números.

	// 1.2 Definiciones
	#define MAX_TAM 10 // Un máximo de 50 objetos.


// ###### 2. Prototipos de funciones: ######

	// 2.1 Definición de la enumeración
	typedef enum { A, B, C } Categoria;

	// 2.2 Definición de la estructura
	typedef struct {
		int id;
		float peso;
		Categoria categoria;
	} Objeto;


	// 2.3 Definición de funciones
	Categoria char_a_categoria(char c);
	int extraer_datos(const char *entrada, int *id, float *peso, char *categoria);
	void imprimir_objeto(Objeto obj);
	void mostrar_ordenado(Objeto objetos[], int n);

// ###### 3. Programa principal (función principal main): ######

int main(int argc, char *argv[]) {
	
	// 3.1  Si en la barra de comando no se han introducido más de 2 argumentos o más de 10, salta un mensaje de error dando directrices del programa al usuario,
	if (argc < 2 || argc > MAX_TAM + 1) {
        printf("\nERROR: Se debe introducir al menos un objeto o maximo 10: <%s> <id1:peso1:cat1> <id2:peso2:cat2> ... (maximo de %d objetos)\n", argv[0], MAX_TAM);
        return 1;
    }

	// Se define la estructura y el numero de obejetos quitandole el ejecutable.
    Objeto objetos[MAX_TAM];
    int num_objetos = argc - 1;

	// 3.2 Se van a extrarer los datos introducidos por consola mediante una función y se van a almacenar en la estructura,
	for (int i = 0; i < num_objetos; i++) {
		int id;
		float peso;
		char categoria;

		if (extraer_datos(argv[i + 1], &id, &peso, &categoria) == 0) {
			printf("\nERROR: en el formato del argumento: %s. El formato adecuado es: <id1:peso1:cat1>\n", argv[i + 1]);
			return 1;
		}

		objetos[i].id = id;
		objetos[i].peso = peso;
		objetos[i].categoria = char_a_categoria(categoria);
	}

    // 3.3 Finalmente, se muestran los objetos ordenados por categoría.
    mostrar_ordenado(objetos, num_objetos);

    return 0;
}

// ###### 4. Codificación de funciones propias: ######

	// 4.1 Función para convertir un carácter de categoría a su tipo enumerado,
	Categoria char_a_categoria(char c) {
		if (c == 'A') return A;
		if (c == 'B') return B;
		return C;  // Por defecto, categoría C si hay un error.
	}


	// 4.2 Función para imprimir un objeto,
	void imprimir_objeto(Objeto obj) {
		char categoria_char;

		if (obj.categoria == A) {
			categoria_char = 'A';
		} else if (obj.categoria == B) {
			categoria_char = 'B';
		} else {
			categoria_char = 'C';
		}

		printf("ID: %d, Peso: %.2f, Categoria: %c\n", obj.id, obj.peso, categoria_char);
	}


	// 4.3 Función para ordenar y mostrar los objetos por categoría A, luego B y finalmente C,
	void mostrar_ordenado(Objeto objetos[], int n) {
		int cat;
		for (cat = A; cat <= C; cat++) {
			int i;
			for (i = 0; i < n; i++) {
				if (objetos[i].categoria == cat) {
					imprimir_objeto(objetos[i]);
				}
			}
		}
	}
	
	// 4.4 Función que se encarga de extrarer los datos del la consola,
	int extraer_datos(const char *entrada, int *id, float *peso, char *categoria) {
    int i = 0;
    char num_buffer[20];
    int num_index = 0;

    // Se extrae el DI en priemr lugar.
    while (entrada[i] != ':' && entrada[i] != '\0') {
        if (num_index < 19) {
            num_buffer[num_index++] = entrada[i];
        }
        i++;
    }
    num_buffer[num_index] = '\0';
    *id = atoi(num_buffer); // Se convierte la cadena en entero.

	// Si no se ha encontrado el : es que esta mal introducido, retorna error.
    if (entrada[i] != ':') return 0;
    i++; num_index = 0;

    // Se extraer el peso en segundo lugar.
    while (entrada[i] != ':' && entrada[i] != '\0') {
        if (num_index < 19) {
            num_buffer[num_index++] = entrada[i];
        }
        i++;
    }
    num_buffer[num_index] = '\0';
    *peso = atof(num_buffer); // Se convierte la cadena en flotante.

	// Si no se ha encontrado el : es que esta mal introducido, retorna error.
    if (entrada[i] != ':') return 0;
    i++;

    // Por ultimo se extrae la categoría.
    *categoria = entrada[i];

    return 1; 
}