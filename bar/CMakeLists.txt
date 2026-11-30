cmake_minimum_required(VERSION 3.16)
project(bar VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bar_lib STATIC
    src/produto.cpp
    src/bebida.cpp
    src/destilado.cpp
    src/petisco.cpp
    src/estoque.cpp)
target_include_directories(bar_lib PUBLIC include)

# O portao de avisos da Unidade I, sobre a biblioteca das classes.
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bar_lib PRIVATE
        -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
        -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
        -Wformat=2 -Werror)
endif()

add_executable(bar_demo src/main.cpp)
target_link_libraries(bar_demo PRIVATE bar_lib)
