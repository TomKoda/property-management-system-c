/**
 * ================================================================================
 *  Archivo: utils.c
 *  
 *  Descripción: Implementación de funciones de uso general.
 *  
 *  Proyecto: Primer Trabajo Práctico Integrador - Laboratorio de Computación II
 *  
 *  Carrera: Tecnicatura en programacion informatica
 *  
 *  Año: 2025 - 1er Cuatrimestre
 *  
 *  Participante:
 *      - Tomas Mesa
 *      - Magali Olivera
 * ================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>

#include <utils.h>
#include <menus_file_paths.h>

#define LINEMAXSIZE 100

/*      << Archivos CSV >>      */

/**
 * @brief Carga en un array dinamico con todo el contenido de un .csv de 2 columnas
 *
 * @param file_name Direccion del archivo a leer
 *
 * @param count_out Puntero a int para almacenar la cantidad de registros
 *
 *
 * @return
 * - Retorna el offset de un array de `relational_item`
 *
 * - De forma implicita retorna la cantidad de registros leidos, modificando el dato en la direccion de `count_out`
 *
 * @note
 * - Trabaja con un struct "`relational_item`" el cual tiene 2 campos (id, item)
 *
 * @date 2025-05-12
 * @version 1.1.0
 */
relational_item *load_CSV(const char *file_path, int *count_out)
{
	int count = 0;
	char line[LINEMAXSIZE];
	relational_item *arr = NULL;

	FILE *file = fopen(file_path, "r");
	if (!file)
	{
		*count_out = 0;
		fprintf(stderr, "[ERROR] - No se pudo abrir el archivo (%s) < %s >\n", file_path, strerror(errno));

		return NULL;
	}

	while (fgets(line, sizeof(line), file))
	{
		line[strcspn(line, "\r\n")] = '\0';

		if (line[0] == '\0')
		{
			continue;
		}

		char *id_token = strtok(line, ",");
		char *item_token = strtok(NULL, ",");

		if (!id_token || !item_token)
		{
			continue;
		}

		arr = realloc(arr, sizeof(relational_item) * (count + 1));
		if (!arr)
		{
			fprintf(stderr, "[ERROR] - No se pudo ampliar el Array < %s >\n", strerror(errno));
			fclose(file);
			*count_out = 0;
			return NULL;
		}
		arr[count].id = strdup(id_token);
		arr[count].item = strdup(item_token);

		count++;
	}

	fclose(file);

	*count_out = count;
	return arr;
}

/**
 * @brief Carga en un array dinamico con los registros de un archivo .CSV filtrados segun `filter_id`
 *
 * @param file_name Direccion del archivo a leer
 *
 * @param count_out Puntero a int para almacenar la cantidad de registros
 *
 * @param filter_id Puntero a char que indica el id de los registros buscasdos
 *
 * @return
 * - Retorna el offset de un array de `relational_item`
 *
 * - De forma implicita retorna la cantidad de registros leidos, modificando el dato en la direccion de `count_out`
 *
 * @note
 * - Trabaja con un struct "`relational_item`" el cual tiene 2 campos de tipo `char *` (id, item)
 *
 * @date 2025-05-19
 * @version 1.0.2
 */
relational_item *filtered_load_CSV(const char *file_path, int *count_out, char *filter_id)
{
	int count = 0;
	char line[LINEMAXSIZE];
	relational_item *arr = NULL;

	FILE *file = fopen(file_path, "r");
	if (!file)
	{
		*count_out = 0;
		fprintf(stderr, "[ERROR] - No se pudo abrir el archivo (%s) < %s >\n", file_path, strerror(errno));

		return NULL;
	}

	while (fgets(line, sizeof(line), file))
	{
		line[strcspn(line, "\r\n")] = '\0';

		if (line[0] == '\0')
		{
			continue;
		}

		char *id_token = strtok(line, ",");
		char *item_token = strtok(NULL, ",");
		if (filter_id)
		{
			if (!id_token || !item_token || strcmp(id_token, filter_id) != 0)
			{
				continue;
			}
		}

		arr = realloc(arr, sizeof(relational_item) * (count + 1));
		if (!arr)
		{
			fprintf(stderr, "[ERROR] - No se pudo ampliar el Array < %s >\n", strerror(errno));
			fclose(file);
			*count_out = 0;
			return NULL;
		}

		arr[count].id = strdup(id_token);
		arr[count].item = strdup(item_token);

		count++;
	}

	fclose(file);

	*count_out = count;
	return arr;
}

void free_relationa_item_arr(relational_item *arr, int count)
{
	for (int i = 0; i < count; i++)
	{
		free(arr[i].id);
		free(arr[i].item);
	}
	free(arr);
}


/*      << Fechas >>      */

bool is_valid_date(const char *str)
{
	int y, m, d;

	// Validar formato general
	if (strlen(str) != 10 || str[4] != '-' || str[7] != '-')
	{
		return false;
	}

	// Extraer los componentes numéricos
	if (sscanf(str, "%4d-%2d-%2d", &y, &m, &d) != 3)
	{
		return false;
	}

	// Rango básico de año
	if (y < 1900 || y > 2100)
		return false;

	// Rango de mes
	if (m < 1 || m > 12)
		return false;

	// Rango de día por mes
	int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	// Año bisiesto
	if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))
	{
		days_in_month[1] = 29;
	}

	if (d < 1 || d > days_in_month[m - 1])
		return false;

	return true;
}

void get_formatted_date(char *buffer, size_t size)
{
	time_t now = time(NULL);
	struct tm *tm_info = localtime(&now);
	strftime(buffer, size, "%Y-%m-%d", tm_info);
}


/*      << Ingreso de datos >>      */

/**
 * @brief Verifica si una cadena representa un número entero válido
 *
 * Utiliza `strtol` para intentar convertir la cadena. La conversión es válida
 * solo si toda la cadena es un número entero sin caracteres sobrantes.
 *
 * @param str Cadena de caracteres a verificar
 * @return `true` si la cadena representa un entero válido, `false` en caso contrario
 *
 * @note Acepta números positivos o negativos, pero no permite espacios ni otros símbolos.
 *
 * @date 2025-05-26
 * @version 1.0.0
 */
bool is_valid_int(const char *str)
{
	if (str == NULL || *str == '\0')
		return false;

	char *endptr;
	strtol(str, &endptr, 10);
	return *endptr == '\0';
}

/**
 * @brief Verifica si una cadena representa un número flotante válido
 *
 * Utiliza `strtof` para intentar convertir la cadena a `float`. La conversión es válida
 * únicamente si toda la cadena es interpretable como un número flotante, sin caracteres sobrantes.
 *
 * @param str Cadena de caracteres a verificar
 * @return `true` si la cadena representa un número flotante válido, `false` en caso contrario
 *
 * @note No acepta notación científica (e.g. "1e5") si no está soportada por la entrada del usuario.
 *
 * @date 2025-05-26
 * @version 1.0.0
 */
bool is_valid_float(const char *str)
{
	char *endptr;
	strtof(str, &endptr);
	return *str != '\0' && *endptr == '\0';
}

/**
 *
 * @brief Lee una línea de texto de la entrada estándar de forma segura
 *
 * @param buffer Puntero al búfer de destino.
 *
 * @param size Tamaño del búfer (incluyendo el carácter nulo)
 *
 * @note
 * - El tamaño minimo de `buffer` es 2 (1 caracter + \0)
 *
 * - `size` incluye el byte para el `\0`.
 *
 * @return
 * - `0`, si se leyó correctamente.
 *
 * - `1`, en caso de error.
 *
 * - `2`, en caso de truncamiento.
 *
 */
int str_reader(char *buffer, size_t size)
{
	// Verificar que el búfer y el tamaño sean válidos
	if (buffer == NULL || size < 2)
		return 1; // Error

	buffer[0] = '\0';

	// Leer la entrada con fgets
	if (fgets(buffer, size, stdin) != NULL)
	{
		// Eliminar salto de línea si existe
		char *newline = strchr(buffer, '\n');
		if (newline != NULL)
		{
			*newline = '\0';
			return 0;
		}

		// Limpiar el búfer de entrada si la línea era demasiado larga
		int c;
		while ((c = getchar()) != '\n' && c != EOF)
			;

		// Verificar si el búfer estaba lleno sin salto de línea
		if (strlen(buffer) == size - 1)
		{
			buffer[size - 1] = '\0';
			return 2; // Aviso de truncamiento
		}
	}
	return 1;
}

/**
 * @brief Solicita al usuario el ingreso de un número entero con validación
 *
 * Muestra un mensaje (`prompt`), lee la entrada del usuario y valida que sea
 * un número entero utilizando `is_valid_int()`. Si la entrada no es válida,
 * vuelve a solicitarla hasta que lo sea.
 *
 * @param prompt Texto que se muestra para pedir la entrada
 * @param buffer_size Tamaño máximo del búfer de entrada (incluyendo `\0`)
 * @return Valor entero ingresado por el usuario
 *
 * @note Utiliza `str_reader()` para la lectura segura de la cadena.
 *
 * @date 2025-05-26
 * @version 1.0.0
 */
int int_input(const char *prompt, const int buffer_size)
{
	char buffer[buffer_size];
	int value;

	while (1)
	{
		printf("%s", prompt);
		str_reader(buffer, buffer_size);

		if (is_valid_int(buffer))
		{
			value = (int)strtol(buffer, NULL, 10);
			break;
		}
		else
		{
			println("\e[0;31mEntrada NO numerica. Intente nuevamente.\e[0m");
		}
	}

	return value;
}

/**
 * @brief Solicita al usuario el ingreso de un número flotante con validación
 *
 * Muestra un mensaje (`prompt`), lee la entrada del usuario como cadena,
 * valida que sea un número flotante válido usando `is_valid_float()`, y
 * repite hasta obtener una entrada válida.
 *
 * @param prompt Texto mostrado al usuario para solicitar la entrada
 * @param buffer_size Tamaño máximo del búfer de entrada (incluyendo `\0`)
 * @return Valor flotante ingresado por el usuario
 *
 * @note Utiliza `str_reader()` para realizar una lectura segura desde la entrada estándar.
 *
 * @date 2025-05-26
 * @version 1.0.0
 */
double float_input(const char *prompt, const int buffer_size)
{
	char buffer[buffer_size];
	double value;

	while (1)
	{
		printf("%s", prompt);
		str_reader(buffer, buffer_size);

		if (is_valid_float(buffer))
		{
			value = strtod(buffer, NULL);
			break;
		}
		else
		{
			printf("Entrada inválida. Intente nuevamente.\n");
		}
	}

	return value;
}


/*      << Array de Registros Libres >>      */

int load_free_registers(int **arr, int *count)
{
	FILE *f = fopen(FREE_REG, "rb");
	if (!f)
	{
		*arr = NULL;
		*count = 0;
		return 0; // No hay archivo todavía, está bien
	}

	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	rewind(f);

	*count = size / sizeof(int);
	*arr = malloc(size);

	if (!*arr)
	{
		fclose(f);
		return -1;
	}

	fread(*arr, sizeof(int), *count, f);
	fclose(f);
	return 1;
}

int save_free_registers(int *arr, int count)
{
	FILE *f = fopen(FREE_REG, "wb");
	if (!f)
		return -1;

	fwrite(arr, sizeof(int), count, f);
	fclose(f);
	return 1;
}

void add_free_register(int **arr, int *count, int id)
{
	//println("Entra add");
	int new_count = *count + 1;
	//println("NewCount");
	int *temp = realloc(*arr, sizeof(int) * new_count);
	//println("Realloc");
	if (!temp)
	{
		println("[ERROR] - No se pudo reasignar memoria");
		return;
	}

	*arr = temp;
	//println("temp a arr");
	(*arr)[*count] = id;
	//println("Agrega id");
	*count = new_count;
	//println("Cambia count");
}

/**
 * @brief Elimina el primer elemento de un array dinámico de enteros,
 * desplazando los valores hacia la izquierda y ajustando el tamaño.
 *
 * @param arr Puntero al puntero del array dinámico a modificar
 * @param size Puntero al entero que representa el tamaño actual del array
 *
 * @note El array es modificado in-place y se actualiza su tamaño.
 *       Si el array queda vacío, se libera y se deja en NULL.
 */
void shift_left_arr(int **arr, int *size)
{
	if (!arr || !(*arr) || *size <= 0)
	{
		return;
	}

	memmove(*arr, *arr + 1, (*size - 1) * sizeof(int));

	int *tmp = realloc(*arr, (*size - 1) * sizeof(int));
	if (tmp)
	{
		*arr = tmp;
	}
	else
	{
		return;
	}
	(*size)--;
}


/*      << General >>      */

/**
 * @brief Intercambia dos bloques de memoria de cualquier tipo de dato.
 *
 * Esta función intercambia el contenido de dos bloques de memoria, permitiendo trabajar con tipos de datos como Int, Float, o cualquier otro tipo.
 *
 * @param a Puntero al primer bloque de memoria que se desea intercambiar.
 * @param b Puntero al segundo bloque de memoria que se desea intercambiar.
 * @param size Tamaño en bytes de cada bloque de memoria.
 *
 * @note
 * - Esta función es segura para intercambiar tipos de datos primitivos (int, float, double, etc.),
 *   structs y arrays.
 *
 * - Si se intercambian punteros, solo se intercambian los punteros, no los datos a los que apuntan.
 *
 */
void swap(void *a, void *b, size_t size)
{
	unsigned char temp[size];

	memmove(temp, a, size);
	memmove(a, b, size);
	memmove(b, temp, size);
}

int partition(void *arr, int low, int high, size_t size, bool (*typeFunc)(void *, void *))
{
	void *pivot = (char *)arr + high * size; // Ultimo elemento como pivot
	int i = low - 1;						 // Índice del menor elemento

	for (int j = low; j < high; j++)
	{
		if (typeFunc((char *)arr + j * size, pivot))
		{ // Si el elemento es menor al pivot
			i++;
			swap((char *)arr + i * size, (char *)arr + j * size, size); // Intercambiamos elementos
		}
	}
	swap((char *)arr + (i + 1) * size, (char *)arr + high * size, size); // Colocamos el pivot en su posición correcta

	return i + 1; // Retornamos la posición final del pivot
}

bool compInt(void *a, void *b) { return *(int *)a < *(int *)b; }

void quicksort(void *arr, int low, int high, size_t size, bool (*typeFunc)(void *, void *))
{
	if (low < high)
	{
		int p = partition(arr, low, high, size, typeFunc); // Obtener la posición del pivot
		quicksort(arr, low, p - 1, size, typeFunc);		   // Ordenar la mitad izquierda
		quicksort(arr, p + 1, high, size, typeFunc);	   // Ordenar la mitad derecha
	}
}

/**
 * @brief Abre un archivo y ejecuta una función (callback) con manejo seguro de errores.
 *
 * Esta función encapsula la apertura y cierre de un archivo, permitiendo ejecutar una función
 * personalizada sobre el archivo abierto. La lógica del procesamiento se delega a un callback,
 * que recibe tanto el puntero al archivo como un puntero a un contexto externo.
 *
 * @param file_path Ruta al archivo que se desea abrir.
 *
 * @param mode Modo de apertura del archivo ("r", "w", "a", etc.).
 *
 * @param callback Función que se ejecutará con el archivo abierto. Debe tener la forma: `void func(FILE *f, void *context)`
 *
 * @param context Puntero genérico a datos externos que serán utilizados por el callback.
 *
 * @note
 * - Si el archivo no puede abrirse, se imprime un mensaje de error a stderr.
 * - El archivo se cierra automáticamente después de ejecutar el callback.
 * - Este diseño permite reutilizar lógica de apertura para múltiples operaciones.
 *
 * @date 2025-05-22
 * @version 1.0.1
 */
void open_do_file(const char *file_path, const char *mode, void (*callback)(FILE *, void *), void *context)
{
	FILE *f = fopen(file_path, mode);
	if (!f)
	{
		fprintf(stderr, "[ERROR] - No se pudo abrir el archivo (%s) < %s >\n", file_path, strerror(errno));
		return;
	}

	callback(f, context);

	fclose(f);
}

void loading_bar(const char *message, int width, int steps, int delay_ms)
{
	println("\n  %s",message);
	printf("[");
	fflush(stdout);
	for (int i = 0; i < width; i++)
		printf(" ");
	printf("]");

	// Mover cursor al inicio de la barra
	printf("\r[");
	fflush(stdout);

	for (int i = 0; i < steps; i++)
	{
		int pos = (i * width) / steps;
		printf("\r[");
		for (int j = 0; j < width; j++)
		{
			if (j <= pos)
				printf("\e[0;32m█\e[0m");
			else
				printf(" ");
		}
		printf("]");
		fflush(stdout);

#ifdef _WIN32
		Sleep(delay_ms); // Windows
#else
		usleep(delay_ms * 1000); // Linux/Mac
#endif
	}
	printf("\n");
}

void clear_screen()
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}


