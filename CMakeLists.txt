cmake_minimum_required(VERSION 3.16)
project(sis VERSION 0.1.0 LANGUAGES CXX)

# Modern C++ (libpqxx 7 requires C++17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SIS_BUILD_TESTS "Build unit and integration tests" OFF)

# Locate libpqxx through pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Core library: everything except main(), so tests can link against it
add_library(sis_core
    src/cli.cpp
    src/database.cpp
    src/logger.cpp
    src/validator.cpp
)
target_include_directories(sis_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)
target_compile_options(sis_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)

if(SIS_BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)
    include(GoogleTest)

    add_executable(sis_tests
        tests/test_validator.cpp
        tests/test_cli.cpp
        tests/test_repository.cpp
    )
    target_link_libraries(sis_tests PRIVATE sis_core GTest::gtest_main)
    target_compile_definitions(sis_tests PRIVATE SIS_SQL_DIR="${CMAKE_SOURCE_DIR}/sql")
    # Integration tests share one database schema, so run tests one at a time
    gtest_discover_tests(sis_tests PROPERTIES RUN_SERIAL TRUE)
endif()
