/**
 * ================================================================================
 *  Archivo: utils.h
 *  
 *  Descripción: Definiciones de rutas utilizadas para cargar menús, opciones y datos del proyecto.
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

#ifndef MENUS_FILE_PATHS_h
#define MENUS_FILE_PATHS_h


/*      << General path >>      */
#define RESOURCES "../resources"
#define MENUS RESOURCES "/menus"
#define OPTIONS RESOURCES "/options"
#define DATA RESOURCES "/data"

/*      << Menu path >>      */
#define MAIN_MENU MENUS "/main_menu.csv"
#define DELETE_MENU MENUS "/delete_menu.csv"
#define UPDATE_MENU MENUS "/update_menu.csv"
#define DISPLAY_MENU MENUS "/display_menu.csv"
#define SEARCH_MENU MENUS "/search_menu.csv"
#define LIST_MENU MENUS "/list_menu.csv"

/*      << Options path >>      */
#define AREAS OPTIONS "/areas.csv"
#define CURRENCY OPTIONS "/currency.csv"
#define LOCATIONS OPTIONS "/locations.csv"
#define PROPERTY_TYPES OPTIONS "/property_types.csv"
#define TRANSACTION_TYPES OPTIONS "/transaction_types.csv"

/*      << Data path >>      */
#define MAIN_FILE DATA "/properties_list.dat"
#define FREE_REG DATA "/free_registers.aux"
#define DELETE_PATH DATA "/deleted_properties_"

#endif