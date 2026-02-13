cmake_minimum_required(VERSION 3.16)
project(vtech_banana_sim VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF sdl2_ttf)

set(SOURCES
    src/main.c
    src/game.c
    src/lcd.c
    src/input.c
    src/sound.c
    src/clock.c
)

add_executable(banana_sim ${SOURCES})

target_include_directories(banana_sim PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
    src
)

target_link_libraries(banana_sim PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    m
)

target_compile_options(banana_sim PRIVATE
    ${SDL2_CFLAGS_OTHER}
    -Wall -Wextra -Wpedantic
)

install(TARGETS banana_sim DESTINATION bin)
