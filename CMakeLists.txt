cmake_minimum_required(VERSION 3.10)
project(MyStackTests C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.11.0 # Or a more recent stable release
)

FetchContent_MakeAvailable(googletest)

# Add MyStack as a library
add_library(MyStack_lib
    src/MyStack.cpp
)

# Include directories for MyStack_lib
target_include_directories(MyStack_lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Add the test executable
add_executable(myUnitTests
    src/myUnitTests.cpp
)

# Include directories for the test executable
target_include_directories(myUnitTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link MyStack_lib and Google Test libraries to the test executable
target_link_libraries(myUnitTests PRIVATE
    MyStack_lib
    GTest::gtest_main
)