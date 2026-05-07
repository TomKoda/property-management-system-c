# Sistema Gestor de Propiedades

Aplicación en **C** para la gestión de propiedades inmobiliarias con persistencia de datos y optimización de archivos binarios.

## Cómo empezar

### Requisitos
* Windows 10/11.
* CMake y un compilador de C (como GCC o MSVC).

### Compilación y Ejecución
1. **Configuración inicial:** Ejecuta `build_project.bat` para montar el proyecto.
2. **Compilar:** Ejecuta `compile.bat` para aplicar cambios en el código.
3. **Ejecutar:** Ejecuta `run.bat` para iniciar el programa.

> **Importante:** Los archivos de datos generados en ejecución (`.dat`, `.aux`, `.xyz`) no se incluyen en el repositorio.
> Dependiendo del flujo utilizado, algunos archivos serán creados automáticamente por el sistema durante su uso.

## Estructura del Proyecto
* `src/`: Lógica principal del sistema.
* `utils/`: Funciones de soporte y manejo específico de propiedades.
* `headers/`: Archivos de cabecera (.h).
* `resources/options/`: Archivos CSV necesarios para validar áreas, monedas y tipos de propiedad.
* `resources/data/`: Carpeta de destino para los archivos generados en ejecución (binarios y backups).

## Funcionalidades
* **Alta:** Carga guiada con validación mediante archivos CSV externos.
* **Baja:** Opción de baja lógica (marcado) o física (eliminación definitiva con backup en `.xyz`).
* **Modificación:** Edición de precio y ubicación por ID.
* **Visualización:** Filtros por ID, tipo de propiedad, operación y rangos de fecha.

## Integrantes
* **Tomás Mesa** - UNSAM
* **Magali Olivera** - UNSAM

**Materia:** Laboratorio de computación 2  
**Profesora:** Monica Hencek