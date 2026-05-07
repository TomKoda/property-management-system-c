/**
 * ================================================================================
 *  Proyecto:       Primer Trabajo Práctico Integrador
 *  Materia:        Laboratorio de Computación II
 *  Profesora:      Monica Hencek
 *  Año:            2025 - 1C
 *  Carrera:        Tecnicatura en programacion informatica
 * 
 *  Descripción:
 *      Sistema de gestión de propiedades con soporte para operaciones de alta,
 *      baja (lógica y física), modificación y visualización.
 *      Implementa además manejo de archivos binarios, control de registros 
 *      libres, filtros de búsqueda y carga de opciones desde archivos externos
 *      simulando tablas relacionales.
 * 
 *  Participantes:
 *      - Tomas Mesa
 *      - Magali Olivera
 * 
 * 
 *  Última actualización: 2025 - 06 - 06
 * ================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#include <properties.h>
#include <utils.h>
#include <menus_file_paths.h>


/*      << Prototipos >>      */

void menu(int **free_registers, int *count_free_registers);

void delete_menu(int **free_registers, int *count_free_registers);

void update_menu();

void display_menu();

void search_menu();

void list_menu();

/*      << Logica principal >>      */
int main(void)
{    
    system("chcp 65001 > nul");
    //first_input();
    //return 0;
    int *free_registers;
    int count_free_registers;
    load_free_registers(&free_registers, &count_free_registers);
    
    clear_screen();
    menu(&free_registers, &count_free_registers);
    
    save_free_registers(free_registers, count_free_registers);
    free(free_registers);
    system("chcp 850 > nul");
    return 0;
}


/*      << Menu principal >>      */
void menu(int **free_registers, int *count_free_registers)
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 5)
    {

        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(MAIN_MENU, "INICIO:", "SALIR");

        switch (opc)
        {
        case 1: // ALTA
            clear_screen();
            create_property(free_registers, count_free_registers);
            break;

        case 2: // BAJA
            clear_screen();
            delete_menu(free_registers, count_free_registers);
            break;
        case 3: // MODIFICACION
            clear_screen();
            update_menu();
            break;
        case 4: // VISUALIZACION
            clear_screen();
            display_menu();
            break;
        case 5: // SALIR
            loading_bar("GUARDANDO ARCHIVOS", 50, 75, 20);
            break;
        default:
            message_flag = !message_flag;

            break;
        }
    }
}


/*      << SubMenus >>      */

void delete_menu(int **free_registers, int *count_free_registers)
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 3)
    {
        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(DELETE_MENU, "BAJA:", "VOLVER");
        switch (opc)
        {
        case 1:
            baja_logica_propiedad(MAIN_FILE);
            break;
        case 2:
            baja_fisica_propiedades(MAIN_FILE, free_registers, count_free_registers);
            break;
        case 3:
            clear_screen();
            break;
        default:
            message_flag = !message_flag;
            break;
        }
    }
}

void update_menu()
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 3)
    {
        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(UPDATE_MENU, "MODIFICACION:", "VOLVER");
        switch (opc)
        {
        case 1:
            modificar_ciudad_barrio(MAIN_FILE);
            break;
        case 2:
            modificar_precio(MAIN_FILE);
            break;
        case 3:
            clear_screen();
            break;
        default:
            message_flag = !message_flag;
            break;
        }
    }
}

void display_menu()
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 3)
    {

        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(DISPLAY_MENU, "VISUALIZACION:", "VOLVER");
        switch (opc)
        {
        case 1:
            clear_screen();
            search_menu();
            break;
        case 2:
            clear_screen();
            list_menu();
            break;
        case 3:
            clear_screen();
            break;
        default:
            message_flag = !message_flag;
            break;
        }
    }
}

void search_menu()
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 3)
    {

        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(SEARCH_MENU, "BUSQUEDA:", "VOLVER");
        switch (opc)
        {
        case 1:
            clear_screen();
            buscar_por_id(MAIN_FILE);
            break;
        case 2:
            clear_screen();
            buscar_por_operacion_y_tipo(MAIN_FILE);
            break;
        case 3:
            clear_screen();
            break;
        default:
            message_flag = !message_flag;
            break;
        }
    }
}

void list_menu()
{
    int message_flag = 0;
    int opc = 0;
    while (opc != 5)
    {

        if (message_flag)
        {
            clear_screen();
            println("\e[4;31mOpcion incorrecta!!\e[0m\n");
            message_flag = !message_flag;
        }
        opc = menu_handler(LIST_MENU, "LISTAR:", "VOLVER");
        switch (opc)
        {
        case 1:
            clear_screen();
            print_all_properties(MAIN_FILE, 0);
            break;
        case 2:
            clear_screen();
            print_all_properties(MAIN_FILE, 1);
            break;
        case 3:
            clear_screen();
            tipo_propiedad(MAIN_FILE);
            break;
        case 4:
            clear_screen();
            rango_fecha(MAIN_FILE);
            break;
        case 5:
            clear_screen();
            break;
        default:
            message_flag = !message_flag;
            break;
        }
    }
}

