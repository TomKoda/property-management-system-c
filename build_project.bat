@echo off
REM Elimina el directorio build si existe
IF exist build (
    rmdir /s /q build
)

REM Crea el directorio y entra
mkdir build
cd build

cls
echo ==========================================
echo          Montando el proyecto ...
echo ==========================================
echo.

REM Configura el proyecto con CMake usando MinGW
cmake -G "MinGW Makefiles" ..

REM Regresa al directorio raíz
cd ..

REM Ejecuta el script de compilación
call compile.bat