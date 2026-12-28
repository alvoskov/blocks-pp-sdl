cmake_minimum_required(VERSION 3.16)

project(blockspp LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED CONFIG COMPONENTS SDL2-static SDL2main)
# find_package(SDL2 REQUIRED)

# ============================================================================
# The game source code
# ============================================================================
set(BLOCKSPP_CORE_SOURCES
    intro.c
    fonts.c
    pieces.c
    runtime.c
    blockspp.c
    video.c
)

# Build textmode as the separate static library to prevent errors due to
# warnings caused by the COMPILE_WARNING_AS_ERROR flag
add_library(textmode STATIC
    textmode/color.c
    textmode/console.c
    textmode/font.c
    textmode/screen.c
    textmode/sound.c
    textmode/text.c
)

target_include_directories(textmode PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/textmode
    ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(textmode PUBLIC
    SDL2::SDL2main 
    SDL2::SDL2-static
    m
)
#    ${SDL2_LIBRARIES}


add_executable(blockspp
    ${BLOCKSPP_CORE_SOURCES}
)

target_link_libraries(blockspp PRIVATE
    textmode
)

# ============================================================================
# Strict compilers warning (only for the game source code)
# ============================================================================
set_target_properties(blockspp PROPERTIES COMPILE_WARNING_AS_ERROR ON)
target_compile_options(blockspp PRIVATE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>:-Wall -Wextra>
    $<$<OR:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>:/W4>
    $<$<OR:$<C_COMPILER_ID:OpenWatcom>,$<CXX_COMPILER_ID:OpenWatcom>>:-wx>
)


target_link_options(blockspp PRIVATE
    $<$<AND:$<CONFIG:Release>,$<C_COMPILER_ID:GNU>>:-s -mwindows>
)
