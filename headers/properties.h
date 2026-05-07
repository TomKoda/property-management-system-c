/**
 * ================================================================================
 *  Archivo: properties.h
 *  
 *  Descripción: Definiciones y prototipos relacionados con el manejo de propiedades.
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

#ifndef PROPERTIES_H
#define PROPERTIES_H

#include <utils.h>

#define CURRENCY_SIZE 5
#define DATE_SIZE 11
#define PROPERTY_TYPE_SIZE 15
#define TRANSACTION_TYPE_SIZE 20
#define LOCATION_SIZE 20
#define AREA_SIZE 30

/**
 * @brief `Struct Property` Representa una propiedad inmobiliaria registrada en el sistema.
 *
 * Contiene información relevante como ubicación, tipo, características físicas, valores monetarios y estado de disponibilidad.
 *
 * CAMPOS:
 *
 * - `id:` Identificador único de la propiedad.
 *
 * - `entry_date:` Fecha de ingreso al sistema (formato "YYYY-MM-DD").
 *
 * - `area:` Zona general.
 *
 * - `location:` Ciudad o barrio específico.
 *
 * - `bedrooms:` Cantidad de dormitorios.
 *
 * - `bathrooms:` Cantidad de baños.
 *
 * - `total_area:` Superficie total del terreno (en m²).
 *
 * - `covered_area:` Superficie cubierta construida (en m²).
 *
 * - `price:` Valor monetario de la propiedad.
 *
 * - `currency:` Tipo de moneda (por ejemplo: "USD", "ARS").
 *
 * - `property_type:` Tipo de propiedad ("Casa", "Departamento", "PH").
 *
 * - `transaction_type:` Tipo de operación ("Venta", "Alquiler", "Alquiler Temporal").
 *
 * - `exit_date:` Fecha de salida del sistema (formato "YYYY-MM-DD").
 *
 * - `status:` Estado de la propiedad (1 = activa, 0 = inactiva).
 *
 * @date 11-05-2025
 * @version 1.0
 */
typedef struct
{
    int id;
    int status;
    int bedrooms;
    int bathrooms;
    double price;
    float total_area;
    float covered_area;
    char currency[CURRENCY_SIZE];
    char entry_date[DATE_SIZE];
    char exit_date[DATE_SIZE];
    char property_type[PROPERTY_TYPE_SIZE];
    char transaction_type[TRANSACTION_TYPE_SIZE];
    char location[LOCATION_SIZE];
    char area[AREA_SIZE];

} property;


/*      << Menus / Opciones >>      */

int menu_handler(const char *menu_file_path, const char *header, const char *extra);

relational_item options_handler(const char *option_file_path, const char *header, char *filter);


/*      << Alta >>      */

/**
 * @brief Contexto de escritura para archivos binarios
 *
 * Estructura auxiliar utilizada para pasar múltiples parámetros a una función de escritura genérica,
 * como `write_file()`. Permite especificar qué datos escribir y en qué posición hacerlo.
 *
 * @param data Puntero genérico a los datos que se desean escribir (ej. un struct `property`)
 * @param register_id Índice del registro en el archivo donde deben escribirse los datos
 */
typedef struct
{
    void *data;
    int register_id;
} write_file_context;

property set_property(int id);

void write_file(FILE *file, void *context);

void create_property(int **free_registers, int *count_free_registers);


/*      << Baja >>      */

void baja_logica_propiedad(const char *filename);

void baja_fisica_propiedades(const char *filename, int **free_registers, int *free_registers_count);


/*      << Modificar >>      */

void modificar_ciudad_barrio(const char *filename);

void modificar_precio(const char *filename);


/*      << Visualizacion >>      */

void print_property(property p);

void print_all_properties(const char *filename, const int print_service);

void buscar_por_id(const char *filename);

void buscar_por_operacion_y_tipo(const char *filename);

void tipo_propiedad(const char *filename);

void rango_fecha(const char *filename);


/*      << General >>      */

char *parse_property(property p);

void first_input();

#endif