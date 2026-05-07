/**
 * ================================================================================
 *  Archivo: properties.c
 *
 *  Descripción: Implementación de funciones relacionadas con le manejo de propiedades.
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

#include <menus_file_paths.h>
#include <properties.h>
#include <utils.h>

#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <ctype.h>

#define FLOAT_INPUT_SIZE 32

/*      << Menus / Opciones >>      */

int menu_handler(const char *menu_file_path, const char *header, const char *extra)
{
    char input[3];
    int opc;
    int count = 0;
    relational_item *menu = load_CSV(menu_file_path, &count);

    println("%s", header);
    int i = 0;
    for (i = 0; i < count; i++)
    {
        println("%s - %s", menu[i].id, menu[i].item);
    }
    if (extra)
    {
        println("%d - %s", i + 1, extra);
    }
    opc = int_input("INGRESE UNA OPCION: ", 3);

    free_relationa_item_arr(menu, count);
    return opc;
}

relational_item options_handler(const char *option_file_path, const char *header, char *filter)
{
    int opc;
    int count = 0;
    int error_flag = 0;
    relational_item *options = filtered_load_CSV(option_file_path, &count, filter);
    do
    {
        clear_screen();
        if (error_flag)
        {
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            error_flag = 0;
        }
        println("%s", header);
        int i = 0;
        for (i = 0; i < count; i++)
        {
            println("%d - %s", i + 1, options[i].item);
        }

        opc = int_input("INGRESE UNA OPCION: ", 4);
        if (!(opc >= 1 && opc <= count))
        {
            error_flag = 1;
        }

    } while (!(opc >= 1 && opc <= count));

    relational_item selected_option = {
        strdup(options[opc - 1].id),
        strdup(options[opc - 1].item)};

    free_relationa_item_arr(options, count);

    return selected_option;
}

/*      << Alta >>      */

/**
 * @brief Crea y devuelve una propiedad con los datos proporcionados por el usuario
 *
 * Esta función inicializa un struct `property` con los valores requeridos para registrar una nueva propiedad.
 * Carga el ID asignado, establece el estado como activo (`status = 1`), guarda la fecha actual como `entry_date`,
 * y solicita al usuario la carga de todos los campos relevantes por medio de entradas validadas o menús de selección.
 *
 * @param id ID único a asignar a la propiedad
 *
 * @return Estructura `property` completamente cargada con la información ingresada por el usuario
 *
 * @note
 * - `entry_date` se completa automáticamente con la fecha del sistema.
 *
 * - `exit_date` se inicializa como cadena vacía.
 *
 * - Los campos `area`, `location`, `property_type`, `transaction_type` y `currency` se obtienen mediante
 *   selección interactiva (función `options_handler()`).
 *
 * - Los campos numéricos (`price`, `total_area`, `covered_area`, `bedrooms`, `bathrooms`) se ingresan por consola
 *   mediante funciones validadoras (`float_input`, `int_input`).
 *
 * @date 2025-05-26
 * @version 1.1.0
 */
property set_property(int id)
{
    property prop;
    prop.id = id;
    prop.status = 1;
    get_formatted_date(prop.entry_date, DATE_SIZE);
    strcpy(prop.exit_date, "-");

    relational_item selected_option;

    selected_option = options_handler(AREAS, "Seleccione un Area:", NULL);
    strcpy(prop.area, selected_option.item);

    selected_option = options_handler(LOCATIONS, "Seleccione una Localidad:", selected_option.id);
    strcpy(prop.location, selected_option.item);

    selected_option = options_handler(PROPERTY_TYPES, "Seleccione el tipo de Propiedad:", NULL);
    strcpy(prop.property_type, selected_option.item);

    selected_option = options_handler(TRANSACTION_TYPES, "Seleccione el tipo de Transaccion:", NULL);
    strcpy(prop.transaction_type, selected_option.item);

    selected_option = options_handler(CURRENCY, "Seleccione la Moneda:", NULL);
    strcpy(prop.currency, selected_option.item);

    clear_screen();
    prop.price = float_input("\nIngrese el precio de la propiedad: ", FLOAT_INPUT_SIZE);
    clear_screen();
    prop.total_area = float_input("\nIngrese el Area Total de la propiedad: ", FLOAT_INPUT_SIZE);
    clear_screen();
    prop.covered_area = float_input("\nIngrese el Area Cubierta de la propiedad: ", FLOAT_INPUT_SIZE);
    clear_screen();
    prop.bedrooms = int_input("\nIngrese la cantidad de habitaciones: ", 5);
    clear_screen();
    prop.bathrooms = int_input("\ningrese la cantidad de baños: ", 10);

    return prop;
}

/**
 * @brief Escribe un registro en un archivo binario en la posición especificada
 *
 * Esta función recibe un puntero a archivo y un contexto con los datos necesarios para escribir
 * una estructura `property` en una posición específica del archivo, determinada por el índice `register_id`.
 * Se usa `fseek` para posicionar el puntero del archivo y `fwrite` para escribir el contenido.
 *
 * @param file Puntero al archivo binario abierto en modo escritura
 * @param context Puntero genérico que debe apuntar a una estructura `write_file_context`, la cual contiene:
 *
 * - `data`: puntero al struct `property` a escribir
 *
 * - `register_id`: posición (índice) donde debe escribirse el registro
 *
 * @note
 * - No realiza validaciones sobre los datos a escribir.
 *
 * - El archivo debe estar abierto en modo que permita escritura con posicionamiento (por ejemplo, `"rb+"` o `"r+b"`).
 *
 * @see write_file_context
 * @date 2025-05-27
 * @version 1.0.0
 */
void write_file(FILE *file, void *context)
{
    write_file_context *ctx = (write_file_context *)context;

    void *data = ctx->data;
    int register_id = ctx->register_id;

    fseek(file, sizeof(property) * register_id, SEEK_SET);
    fwrite(data, sizeof(property), 1, file);
}

void create_property(int **free_registers, int *count_free_registers)
{
    int register_id = (*free_registers)[0];
    property data = set_property(register_id);
    write_file_context context = {&data, register_id};

    open_do_file(MAIN_FILE, "rb+", write_file, &context);

    if (*count_free_registers == 1)
    {
        (*free_registers)[0]++;
    }
    else
    {
        shift_left_arr(free_registers, count_free_registers);
    }
    save_free_registers(*free_registers, *count_free_registers);

    clear_screen();
    println("\e[4;32mSe cargo la propiedad correctamente\e[0m\n");
}

/*      << Baja >>      */

void baja_logica_propiedad(const char *filename)
{
    char input[10];
    int id;

    // Validar entrada de ID
    do
    {
        printf("Ingrese el ID de la propiedad a dar de baja: ");
        str_reader(input, sizeof(input));
    } while (!is_valid_int(input) || (id = atoi(input)) < 0);

    FILE *f = fopen(filename, "rb+");
    if (!f)
    {
        perror("[ERROR] No se pudo abrir el archivo");
        return;
    }

    fseek(f, sizeof(property) * id, SEEK_SET);

    property p;
    if (fread(&p, sizeof(property), 1, f) != 1 || p.status == 0)
    {
        clear_screen();
        println("\e[4;31mNo se encontró una propiedad activa con ese ID.\e[0m\n");
        fclose(f);
        return;
    }

    println("\nPropiedad encontrada:");

    print_property(p);

    printf("¿Está seguro que quiere dar de baja esta propiedad? (s/n): ");
    str_reader(input, sizeof(input));

    clear_screen();

    char confirm = tolower(input[0]);
    if (confirm != 's')
    {
        println("\e[4;37mOperación cancelada.\e[0m\n");
        fclose(f);
        return;
    }

    //
    p.status = 0;
    get_formatted_date(p.exit_date, DATE_SIZE);

    fseek(f, sizeof(property) * id, SEEK_SET);
    fwrite(&p, sizeof(property), 1, f);
    fclose(f);

    println("\e[4;32mLa propiedad fue dada de baja correctamente.\e[0m\n");
}

void baja_fisica_propiedades(const char *filename, int **free_registers, int *count_free_registers)
{
    FILE *main_file = fopen(filename, "rb+");
    rewind(main_file);
    if (!main_file)
    {
        fprintf(stderr, "[ERROR] - No se pudo abrir el archivo de propiedades < %s >\n", strerror(errno));
        return;
    }

    char date[DATE_SIZE];
    get_formatted_date(date, DATE_SIZE);
    char delete_file_path[64];
    snprintf(delete_file_path, sizeof(delete_file_path), "%s%s%s", DELETE_PATH, date, ".xyz");

    FILE *delete_file = fopen(delete_file_path, "a");
    if (!delete_file)
    {
        fprintf(stderr, "[ERROR] - No se pudo abrir el archivo de backup < %s >\n", strerror(errno));
        return;
    }

    property p_vacia = {0, 0, 0, 0, 0, 0, 0, "-", "-", "-", "-", "-", "-", "-"};
    property p_leida;
    char *p_str = NULL;

    int i = 0;
    long pos = 0;

    while (fread(&p_leida, sizeof(property), 1, main_file))
    {
        // print_property(p_leida);

        if (p_leida.status == 0 && strcmp(p_leida.entry_date, "-") != 0)
        {
            // println("Entra IF");
            p_str = parse_property(p_leida);
            // println("%s", p_str);
            if (!p_str)
            {
                println("Str NULL");
            }
            // println("Parsea");
            if (fputs(p_str, delete_file) == EOF)
            {
                println("[ERROR] - Error al escribir en archivo de backup\n");
                break;
            }
            fflush(delete_file);
            // println("Escribe .aux");
            free(p_str);
            // println("Libera str");

            add_free_register(free_registers, count_free_registers, p_leida.id);
            // println("Agrega registro");

            pos = ftell(main_file);
            fseek(main_file, -sizeof(property), SEEK_CUR);
            fwrite(&p_vacia, sizeof(property), 1, main_file);
            fflush(main_file);
            fseek(main_file, pos, SEEK_SET);
        }
        i++;
    }

    fclose(main_file);
    fclose(delete_file);

    quicksort(*free_registers, 0, *count_free_registers - 1, sizeof(int), compInt);
    save_free_registers(*free_registers, *count_free_registers);

    clear_screen();
    println("\e[4;32mSe realizo la baja FISICA - Creado/Actualizado <%s>\e[0m\n", delete_file_path);
}

/*      << Modificar >>      */

void modificar_ciudad_barrio(const char *filename)
{ // modificar ciudadd
    char input[10];
    int id;

    do
    {
        printf("Ingrese el ID de la propiedad a modificar la ciudad: ");
        str_reader(input, sizeof(input));
    } while (!is_valid_int(input) || (id = atoi(input)) < 0);

    FILE *f = fopen(filename, "rb+");
    if (!f)
    {
        perror("[ERROR] No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrado = 0;
    long pos;

    while (fread(&p, sizeof(property), 1, f) == 1)
    {
        if (p.id == id && p.status == 1)
        {
            encontrado = 1;
            pos = ftell(f) - sizeof(property);
            break;
        }
    }

    if (!encontrado)
    {
        clear_screen();
        println("\e[4;31mNo se encontró una propiedad activa con ese ID.\e[0m\n");
        fclose(f);
        return;
    }

    println("Propiedad encontrada:\nID: %d | Ciudad/Barrio: %s | Precio: %.2f\n", p.id, p.location, p.price);
    printf("¿Está seguro que desea modificar esta propiedad? (s/n): ");
    str_reader(input, sizeof(input));
    clear_screen();
    if (tolower(input[0]) != 's')
    {
        println("\e[4;37mOperación cancelada.\e[0m\n");
        fclose(f);
        return;
    }

    relational_item selected_area = options_handler(AREAS, "Seleccione un Área:", NULL);
    relational_item selected_location = options_handler(LOCATIONS, "Seleccione una Localidad:", selected_area.id);

    strcpy(p.area, selected_area.item);
    strcpy(p.location, selected_location.item);

    fseek(f, pos, SEEK_SET);
    fwrite(&p, sizeof(property), 1, f);
    fclose(f);
    clear_screen();
    println("\e[4;32mModificación realizada con éxito.\e[0m\n");
}

void modificar_precio(const char *filename)
{

    char input[10];
    int id;

    do
    {
        printf("Ingrese el ID de la propiedad a modificar el Precio: ");
        str_reader(input, sizeof(input));
    } while (!is_valid_int(input) || (id = atoi(input)) < 0);

    FILE *f = fopen(filename, "rb+");
    if (!f)
    {
        perror("[ERROR] No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrado = 0;
    long pos;

    while (fread(&p, sizeof(property), 1, f) == 1)
    {
        if (p.id == id && p.status == 1)
        {
            encontrado = 1;
            pos = ftell(f) - sizeof(property);
            break;
        }
    }

    if (!encontrado)
    {
        clear_screen();
        println("\e[4;31mNo se encontró una propiedad activa con ese ID.\e[0m\n");
        fclose(f);
        return;
    }

    println("Propiedad encontrada:\nID: %d | Ciudad/Barrio: %s | Precio: %.2f\n", p.id, p.location, p.price);
    printf("¿Está seguro que desea modificar esta propiedad? (s/n): ");
    str_reader(input, sizeof(input));
    if (tolower(input[0]) != 's')
    {
        clear_screen();
        println("\e[4;37mOperación cancelada.\e[0m\n");
        fclose(f);
        return;
    }
    float precioInput;
    do
    {
        precioInput = float_input("Ingrese nuevo precio: ", FLOAT_INPUT_SIZE);
        if (precioInput < 0)
        {
            clear_screen();
            printf("\e[4;31mOpción inválida.\e[0m\n");
        }
    } while (precioInput < 0);

    p.price = precioInput;
    fseek(f, pos, SEEK_SET);
    fwrite(&p, sizeof(property), 1, f);
    fclose(f);

    clear_screen();
    println("\e[4;32mModificación realizada con éxito.\e[0m\n");
}

/*      << Visualizacion >>      */

void print_property(property p)
{
    println("\e[4;37mDatos de Sistema:\e[0m");
    println("  ID: %d  |  Estado: %s", p.id, p.status == 1 ? "Activo" : "Inactivo");
    println("  Fecha Ingreso: %s  |  Fecha Salida: %s", p.entry_date, p.exit_date);
    println("\e[4;37mDatos de Propiedad:\e[0m");
    println("  %s En %s", p.property_type, p.transaction_type);
    println("  Ubicacion: %s, %s", p.area, p.location);
    println("  Area Total: %.2f m²  |  Cubierta: %.2f m²", p.total_area, p.covered_area);
    println("  Dormitorios: %d  |  Baños: %d", p.bedrooms, p.bathrooms);
    println("  Precio: %.2f %s", p.price, p.currency);
    println("\e[4;37m                                                                                \e[0m");
}

void print_all_properties(const char *filename, const int print_service)
{
    FILE *f = fopen(filename, "rb");
    if (!f)
    {
        perror("[ERROR] - No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrados = 0;
    clear_screen();

    while (fread(&p, sizeof(property), 1, f))
    {
        if (strcmp(p.entry_date, "-") != 0)
        {
            if (print_service == 1 && p.status == 0)
            {
                continue;
            }
            if (encontrados == 0)
            {
                println("\e[4;32mPropiedades encontradas:\e[0m\n");
            }
            print_property(p);
            encontrados++;
        }
    }
    fclose(f);

    if (encontrados == 0)
    {
        clear_screen();
        println("\e[4;31mNo se encontraron propiedades con los criterios seleccionados.\e[0m\n");
        return;
    }
    else
    {
        println("\nPresione una tecla para continuar....\n");
        getchar();
        clear_screen();
    }
}

void buscar_por_id(const char *filename)
{
    char input[10];
    int id;
    do
    {
        printf("Ingrese el ID de la propiedad a buscar: ");
        str_reader(input, sizeof(input));
    } while (!is_valid_int(input) || (id = atoi(input)) < 0);

    FILE *f = fopen(filename, "rb+");
    if (!f)
    {
        perror("[ERROR] - No se pudo abrir el archivo");
        return;
    }

    fseek(f, sizeof(property) * id, SEEK_SET);
    property p;

    if (fread(&p, sizeof(property), 1, f))
    {
        if (strcmp(p.entry_date, "-") != 0)
        {
            fclose(f);

            println("\n\e[4;32mPropiedad Encontrada:\e[0m\n");
            print_property(p);

            println("\nPresione una tecla para continuar....\n");
            getchar();
            clear_screen();
            return;
        }
    }
    fclose(f);

    clear_screen();
    println("\e[4;31mNo se encontró la propiedad.\e[0m\n");
}

void buscar_por_operacion_y_tipo(const char *filename)
{
    relational_item operacion = options_handler(TRANSACTION_TYPES, "Seleccione un tipo de operación:", NULL);
    relational_item tipo = options_handler(PROPERTY_TYPES, "Seleccione un tipo de propiedad:", NULL);

    FILE *f = fopen(filename, "rb+");
    if (!f)
    {
        perror("[ERROR] No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrados = 0;

    while (fread(&p, sizeof(property), 1, f) == 1)
    {
        if (strcmp(p.transaction_type, operacion.item) == 0 &&
            strcmp(p.property_type, tipo.item) == 0)
        {
            if (encontrados == 0)
            {
                println("\e[4;32mPropiedades encontradas:\e[0m\n");
            }
            encontrados++;
            print_property(p);
        }
    }
    fclose(f);

    if (encontrados == 0)
    {
        clear_screen();
        println("\e[4;31mNo se encontraron propiedades con los criterios seleccionados.\e[0m\n");
    }
    else
    {
        println("\nPresione una tecla para continuar....\n");
        getchar();
        clear_screen();
    }
}

void tipo_propiedad(const char *filename)
{ // tipo prop
    relational_item tipo = options_handler(PROPERTY_TYPES, "Seleccione un tipo de propiedad:", NULL);

    FILE *f = fopen(filename, "rb");
    if (!f)
    {
        perror("[ERROR] - No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrados = 0;

    while (fread(&p, sizeof(property), 1, f) == 1)
    {
        if (strcmp(p.property_type, tipo.item) == 0)
        {
            if (encontrados == 0)
            {
                println("\e[4;32mPropiedades encontradas:\e[0m\n");
            }
            print_property(p);
            encontrados++;
        }
    }
    fclose(f);

    if (encontrados == 0)
    {
        clear_screen();
        println("\e[4;31mNo se encontraron propiedades con los criterios seleccionados.\e[0m\n");
    }
    else
    {
        println("\nPresione una tecla para continuar....\n");
        getchar();
        clear_screen();
    }
}

void rango_fecha(const char *filename)
{ // rango fecha
    char from[DATE_SIZE], to[DATE_SIZE];
    int error_flag = 0;
    do
    {
        if (error_flag)
        {
            println("\e[0;31mFecha Invalida!!\e[0m\n");
            error_flag = 0;
        }
        printf("Ingrese fecha DESDE (YYYY-MM-DD): ");
        str_reader(from, DATE_SIZE);

        if (!(is_valid_date(from)))
        {
            error_flag = 1;
        }

    } while (!(is_valid_date(from)));

    error_flag = 0;
    do
    {
        if (error_flag)
        {
            println("\e[0;31mFecha Invalida!!\e[0m\n");
            error_flag = 0;
        }
        printf("Ingrese fecha HASTA (YYYY-MM-DD): ");
        str_reader(to, DATE_SIZE);

        if (!(is_valid_date(to)))
        {
            error_flag = 1;
        }

    } while (!(is_valid_date(to)));

    FILE *f = fopen(filename, "rb");
    if (!f)
    {
        perror("[ERROR] - No se pudo abrir el archivo");
        return;
    }

    property p;
    int encontrados = 0;

    while (fread(&p, sizeof(property), 1, f) == 1)
    {
        if (strcmp(p.entry_date, from) >= 0 && strcmp(p.entry_date, to) <= 0)
        {
            if (encontrados == 0)
            {
                clear_screen();
                println("\e[4;32mPropiedades encontradas:\e[0m\n");
            }
            print_property(p);
            encontrados++;
        }
    }
    fclose(f);

    if (encontrados == 0)
    {
        clear_screen();
        println("\e[4;31mNo se encontraron propiedades con los criterios seleccionados.\e[0m\n");
    }
    else
    {
        println("\nPresione una tecla para continuar....\n");
        getchar();
        clear_screen();
    }
}

/*      << General >>      */

char *parse_property(property p)
{
    size_t len = 0;
    len = snprintf(NULL, len, "%d,%d,%d,%d,%f,%f,%f,%s,%s,%s,%s,%s,%s,%s", p.id, p.status, p.bedrooms, p.bathrooms, p.price, p.total_area, p.covered_area, p.currency, p.entry_date, p.exit_date, p.property_type, p.transaction_type, p.location, p.area);

    // println("LEN: %d", len);
    char *p_str = calloc(1, (sizeof(*p_str)) * (len + 1));
    if (!p_str)
    {
        fprintf(stderr, "[ERROR] - Falta de memoria < %s >\n", strerror(errno));
        return NULL;
    }

    snprintf(p_str, len + 2, "%d,%d,%d,%d,%f,%f,%f,%s,%s,%s,%s,%s,%s,%s\n", p.id, p.status, p.bedrooms, p.bathrooms, p.price, p.total_area, p.covered_area, p.currency, p.entry_date, p.exit_date, p.property_type, p.transaction_type, p.location, p.area);
    // println("%s", p_str);
    return p_str;
}

void first_input()
{
    int *free_registers = {0};
    FILE *f = fopen(FREE_REG, "wb");
    if (!f)
    {
        perror("No se puede Abrir");
        return;
    }

    fwrite(&free_registers, sizeof(free_registers), 1, f);
    fclose(f);
}
