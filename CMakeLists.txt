cmake_minimum_required(VERSION 3.16)
project(pesca VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pesca_lib
    src/equipamento_pesca.cpp
    src/carretilha.cpp
    src/vara_pesca.cpp
    src/isca_artificial.cpp
    src/erros_pesca.cpp
    src/registro_captura.cpp
)

target_include_directories(pesca_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(pesca_lib
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wold-style-cast
        -Wcast-align
        -Wconversion
        -Wsign-conversion
        -Wnon-virtual-dtor
        -Wdouble-promotion
        -Wformat=2
        -Werror
)

add_executable(pesca_app src/main.cpp)
target_link_libraries(pesca_app PRIVATE pesca_lib)
target_compile_options(pesca_app
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wold-style-cast
        -Wcast-align
        -Wconversion
        -Wsign-conversion
        -Wnon-virtual-dtor
        -Wdouble-promotion
        -Wformat=2
        -Werror
)