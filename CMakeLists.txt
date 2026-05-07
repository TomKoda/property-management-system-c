cmake_minimum_required(VERSION 3.10)

# Nombre del proyecto
project(projectProperties C)

set(CMAKE_C_STANDARD 99)

file (GLOB UTILS_SRC utils/*.c)

string( REPLACE "/DNDEBUG" "" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
string( REPLACE "/DNDEBUG" "" CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")

# Agregar los archivos fuente
add_executable(projectProperties 
    src/main.c 
    ${UTILS_SRC}
)

# Incluir el directorio con los headers
include_directories(${CMAKE_SOURCE_DIR}/headers)