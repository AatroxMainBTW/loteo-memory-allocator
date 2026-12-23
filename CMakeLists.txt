cmake_minimum_required(VERSION 3.24)
project(loteo C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (PROJECT_IS_TOP_LEVEL)
    add_compile_options(-Wall -Wextra -g -fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(loteo STATIC src/loteo.c)
target_include_directories(loteo PUBLIC src)

if (PROJECT_IS_TOP_LEVEL)
    add_executable(loteo_c src/main.c)
    target_link_libraries(loteo_c PRIVATE loteo)

    add_executable(loteo_tests tests/test_main.c tests/test_helper.c)
    target_link_libraries(loteo_tests PRIVATE loteo)
endif()
