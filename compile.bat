@echo off
cls
cd build

echo ==========================================
echo        Compilando el proyecto...
echo ==========================================
echo.

cmake --build .

echo.
pause
cls

echo ==========================================
echo             Proyecto Compilado
echo ==========================================
echo.