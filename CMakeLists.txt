cmake_minimum_required(VERSION 3.20)
project(TinyDB LANGUAGES CXX)

enable_testing()
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(tinydb_tests tests/unit/toolchain_test.cpp)
target_compile_features(tinydb_tests PRIVATE cxx_std_20)
target_compile_options(tinydb_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
set_target_properties(tinydb_tests PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(tinydb_tests PRIVATE GTest::gtest_main)

gtest_discover_tests(tinydb_tests)

option(TINYDB_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(TINYDB_ENABLE_SANITIZERS)
    target_compile_options(tinydb_tests PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -fno-sanitize-recover=undefined
    )
    target_link_options(tinydb_tests PRIVATE
        -fsanitize=address,undefined
    )
endif()