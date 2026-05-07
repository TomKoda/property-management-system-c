/**
 * ================================================================================
 *  Archivo: utils.h
 *  
 *  Descripción: Definiciones y prototipos de uso general (input, validación, archivos, etc.)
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

#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define println(fmt, ...) printf(fmt "\n", ##__VA_ARGS__)

/*      << Archivos CSV >>      */
typedef struct 
{
    char *id;
    char *item;
}relational_item;

relational_item *load_CSV(const char *file_name, int *count_out);
relational_item *filtered_load_CSV(const char *file_name, int *count_out, char *filter_id);

void free_relationa_item_arr(relational_item *arr, int count);


/*      << Fechas >>      */

bool is_valid_date(const char *str);

void get_formatted_date(char *buffer, size_t size);


/*      << Ingreso de datos >>      */

bool is_valid_int(const char *str);
bool is_valid_float(const char *str);

int str_reader(char *buffer, size_t size);
int int_input(const char *prompt, const int buffer_size);
double float_input(const char *prompt, const int buffer_size);


/*      << Array de Registros Libres >>      */

int load_free_registers(int **arr, int *count);
int save_free_registers(int *arr, int count);
void add_free_register(int **arr, int *count, int id);
void shift_left_arr(int **arr, int *size);


/*      << General >>      */

bool compInt(void *a, void *b);

void quicksort(void *arr, int low, int high, size_t size, bool (*typeFunc)(void *, void *));

void open_do_file(const char * file_path, const char *mode, void (*process)(FILE *, void *), void *context);

void loading_bar(const char *message, int width, int steps, int delay_ms);

void clear_screen();

#endif