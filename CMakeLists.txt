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

# Automatiske tests. Kan fravælges med -DBUILD_TESTING=OFF.
include(CTest)

if(BUILD_TESTING)
    add_executable(P1_tests
        tests/test_p1.c
        src/constraints.c
        src/fairness.c
        src/file_handler.c
        src/greedy.c
        src/local_search.c
        src/employee.c
        src/schedule.c
        src/menu.c
        src/automatic_schedule.c
        src/template.c
    )

    target_include_directories(P1_tests PRIVATE include)

    if(MSVC)
        target_compile_options(P1_tests PRIVATE /utf-8)
    endif()

    # Hver test har sin egen arbejdsmappe og sine egne testfiler.
    # Programmet bruger ../src/ som relativ sti.
    foreach(test_name IN ITEMS
        rolle alder overlap hviletid fridoegn tildeling historisk_hviletid
        fairness prioritering historisk_afvigelse filformat varighed uge
        greedy local_search historikfil
    )
        set(test_dir "${CMAKE_CURRENT_BINARY_DIR}/ctest-data/${test_name}")
        file(MAKE_DIRECTORY "${test_dir}/run" "${test_dir}/src/vagtplaner")
        add_test(NAME ${test_name} COMMAND P1_tests ${test_name})
        set_tests_properties(${test_name} PROPERTIES
            WORKING_DIRECTORY "${test_dir}/run"
            TIMEOUT 20
        )
    endforeach()
endif()
