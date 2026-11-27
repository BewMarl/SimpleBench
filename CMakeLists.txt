cmake_minimum_required(VERSION 3.20)

project(SimpleBench
    DESCRIPTION "A lightweight desktop workbench"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

message(STATUS "")
message(STATUS "================================================")
message(STATUS "  Building SimpleBench")
message(STATUS "================================================")
message(STATUS "[1/3] Configuring source files")

find_package(SDL2 2.0 CONFIG QUIET)

if(TARGET SDL2::SDL2)
    set(SIMPLEBENCH_SDL2_TARGET SDL2::SDL2)
elseif(TARGET SDL2::SDL2-static)
    set(SIMPLEBENCH_SDL2_TARGET SDL2::SDL2-static)
else()
    include(FetchContent)

    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL2_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
    set(SDL2_DISABLE_SDL2MAIN ON CACHE BOOL "" FORCE)
    set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
    set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
    set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
    set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)
    set(SDL_POWER OFF CACHE BOOL "" FORCE)
    set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
    set(SDL_OPENGL OFF CACHE BOOL "" FORCE)
    set(SDL_OPENGLES OFF CACHE BOOL "" FORCE)
    set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.11
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SDL2)

    if(TARGET SDL2::SDL2-static)
        set(SIMPLEBENCH_SDL2_TARGET SDL2::SDL2-static)
    elseif(TARGET SDL2-static)
        set(SIMPLEBENCH_SDL2_TARGET SDL2-static)
    elseif(TARGET SDL2::SDL2)
        set(SIMPLEBENCH_SDL2_TARGET SDL2::SDL2)
    elseif(TARGET SDL2)
        set(SIMPLEBENCH_SDL2_TARGET SDL2)
    else()
        message(FATAL_ERROR "SDL2 was fetched, but no usable SDL2 target was created.")
    endif()
endif()

add_executable(SimpleBench
    Src/main.c
    Src/ui/ui.c
    Drivers/src/window.c
    Drivers/src/uart.c
)

target_include_directories(SimpleBench PRIVATE
    Src/ui
    Drivers/inc
)

target_compile_features(SimpleBench PRIVATE c_std_11)
target_compile_definitions(SimpleBench PRIVATE SDL_MAIN_HANDLED)
target_link_libraries(SimpleBench PRIVATE ${SIMPLEBENCH_SDL2_TARGET})

if(MSVC)
    target_compile_options(SimpleBench PRIVATE /W4 /permissive- /utf-8)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(SimpleBench PRIVATE -Wall -Wextra -Wpedantic)
endif()

message(STATUS "[2/3] Compiling SimpleBench")
message(STATUS "[3/3] Output: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_custom_command(TARGET SimpleBench POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "================================================"
    COMMAND ${CMAKE_COMMAND} -E echo "  SimpleBench build complete"
    COMMAND ${CMAKE_COMMAND} -E echo "================================================"
)

option(SIMPLEBENCH_BUILD_TESTS "Build SimpleBench unit tests" OFF)

if(SIMPLEBENCH_BUILD_TESTS)
    enable_language(CXX)
    include(CTest)
    add_subdirectory(Tests)
endif()