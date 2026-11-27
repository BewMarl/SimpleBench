include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG b514bdc898e2951020cbdca1304b75f5950d1f59
)
FetchContent_Declare(
    fff
    GIT_REPOSITORY https://github.com/meekrosoft/fff.git
    GIT_TAG 5111c61e1ef7848e3afd3550044a8cf4405f4199
)
FetchContent_MakeAvailable(googletest fff)

include(GoogleTest)

add_executable(SimpleBenchTests
    ui_test.cpp
    "${PROJECT_SOURCE_DIR}/Src/ui/ui.c"
)

target_include_directories(SimpleBenchTests PRIVATE
    "${PROJECT_SOURCE_DIR}/Src/ui"
    "${PROJECT_SOURCE_DIR}/Drivers/inc"
)

target_compile_features(SimpleBenchTests PRIVATE cxx_std_17)
target_link_libraries(SimpleBenchTests PRIVATE
    GTest::gtest_main
    fff
)

gtest_discover_tests(SimpleBenchTests)
