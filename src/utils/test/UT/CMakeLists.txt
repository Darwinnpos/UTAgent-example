cmake_minimum_required(VERSION 3.15)
project(logger.cpp_ut)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Coverage flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-arcs -ftest-coverage")

# Find GTest (from conan or system)
find_package(GTest REQUIRED)

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/inc
    ${PROJECT_SOURCE_DIR}/stub
    ${SOURCE_DIR}
)

# Collect test sources
file(GLOB_RECURSE TEST_SOURCES "unittest/*.cpp")
file(GLOB_RECURSE STUB_SOURCES "stub/*.cpp")

# Create test executable
add_executable(ut_runner
    ${TEST_SOURCES}
    ${STUB_SOURCES}
)

target_link_libraries(ut_runner
    GTest::gtest
    GTest::gtest_main
    pthread
    gcov
)

# Enable testing
enable_testing()
add_test(NAME unit_tests COMMAND ut_runner)

# Custom target for running tests with coverage
add_custom_target(coverage
    COMMAND ut_runner
    COMMAND gcov -r ${CMAKE_BINARY_DIR}/CMakeFiles/ut_runner.dir/unittest/*.gcno
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS ut_runner
    COMMENT "Running tests and generating coverage"
)
