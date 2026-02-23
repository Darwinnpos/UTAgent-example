cmake_minimum_required(VERSION 3.15)
project(example_project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Coverage flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-arcs -ftest-coverage")

# Find GTest
find_package(GTest REQUIRED)

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/UT/inc
    ${PROJECT_SOURCE_DIR}/UT/stub
)

# Collect sources
file(GLOB_RECURSE SRC_SOURCES "src/*.cpp")
file(GLOB_RECURSE TEST_SOURCES "UT/unittest/*.cpp")
file(GLOB_RECURSE STUB_SOURCES "UT/stub/*.cpp")

# Create test executable
add_executable(ut_runner
    ${SRC_SOURCES}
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
