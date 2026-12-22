cmake_minimum_required(VERSION 3.24)
project(loteo_c C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
set(FETCHCONTENT_QUIET OFF)

add_executable(${PROJECT_NAME} src/main.c
                               src/loteo.h
                               src/loteo.c)
target_compile_options(loteo_c PRIVATE -Wall -Wextra)
target_compile_options(loteo_c PRIVATE -g -fsanitize=address,undefined)
target_link_options(loteo_c PRIVATE -fsanitize=address,undefined)

add_executable(loteo_tests tests/test_main.c
                           tests/test_helper.c
                           src/loteo.c)
target_include_directories(loteo_tests PRIVATE src)
target_compile_options(loteo_tests PRIVATE -Wall -Wextra -g -fsanitize=address,undefined)
target_link_options(loteo_tests PRIVATE -fsanitize=address,undefined)

if (APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()