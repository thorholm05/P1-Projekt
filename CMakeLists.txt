cmake_minimum_required(VERSION 4.3)
project(untitled C)

set(CMAKE_C_STANDARD 17)

add_executable(untitled
    src/main.c
    src/employee.c
    src/schedule.c
    src/constraints.c
    src/fairness.c
    src/greedy.c
    src/local_search.c
    src/file_handler.c
    src/menu.c
)

target_include_directories(untitled PRIVATE include)
