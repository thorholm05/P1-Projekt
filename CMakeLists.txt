cmake_minimum_required(VERSION 3.20)
project(P1_Projekt C)

set(CMAKE_C_STANDARD 17)

add_executable(P1_Projekt
    src/main.c
    src/employee.c
    src/schedule.c
    src/constraints.c
    src/fairness.c
    src/greedy.c
    src/local_search.c
    src/file_handler.c
    src/menu.c
        include/types.h
        src/automatic_schedule.c
        include/automatic_schedule.h
        src/todo.c
        src/template.c
        include/template.h
)

target_include_directories(P1_Projekt PRIVATE include)

if(MSVC)
    target_compile_options(P1_Projekt PRIVATE /utf-8)
endif()
