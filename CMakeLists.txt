cmake_minimum_required(VERSION 3.16)
project(bar VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_GUI "Construir a interface Qt Widgets" ON)

function(aplicar_portao alvo)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${alvo} PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
            -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
            -Wformat=2 -Woverloaded-virtual -Werror)
    elseif(MSVC)
        target_compile_options(${alvo} PRIVATE /W4 /WX /permissive- /utf-8)
    endif()
endfunction()

add_library(bar_lib STATIC
    src/produto.cpp
    src/bebida.cpp
    src/destilado.cpp
    src/petisco.cpp
    src/estoque.cpp
    src/erros.cpp
    src/exemplo.cpp)
target_include_directories(bar_lib PUBLIC include)
aplicar_portao(bar_lib)

add_executable(bar_demo src/main.cpp src/terminal/terminal_bar.cpp src/terminal/saida.cpp)
target_include_directories(bar_demo PRIVATE src/terminal)
target_link_libraries(bar_demo PRIVATE bar_lib)
aplicar_portao(bar_demo)

include(CTest)
if(BUILD_TESTING)
    add_executable(teste_nucleo tests/teste_nucleo.cpp)
    target_link_libraries(teste_nucleo PRIVATE bar_lib)
    aplicar_portao(teste_nucleo)
    add_test(NAME nucleo COMMAND teste_nucleo)
    add_test(NAME vivos_zero
        COMMAND ${CMAKE_COMMAND} -DPROGRAMA=$<TARGET_FILE:bar_demo>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/verificar_terminal.cmake)
endif()

if(BUILD_GUI)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(bar_gui src/gui/main_gui.cpp src/gui/janela_bar.cpp src/gui/janela_bar.hpp)
    target_include_directories(bar_gui PRIVATE src/gui)
    target_link_libraries(bar_gui PRIVATE bar_lib Qt6::Widgets)
    aplicar_portao(bar_gui)

    if(BUILD_TESTING)
        add_executable(teste_gui tests/teste_gui.cpp src/gui/janela_bar.cpp src/gui/janela_bar.hpp)
        target_include_directories(teste_gui PRIVATE src/gui)
        target_link_libraries(teste_gui PRIVATE bar_lib Qt6::Widgets)
        aplicar_portao(teste_gui)
        add_test(NAME gui COMMAND teste_gui)
        set_tests_properties(gui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 20)
    endif()
endif()
