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

if(WIN32)
    target_compile_definitions(SimpleBench PRIVATE
        UNICODE
        _UNICODE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    target_link_libraries(SimpleBench PRIVATE gdi32 user32)
endif()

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