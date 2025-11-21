# Google Test Project: MyStack

This project demonstrates the use of the Google Test framework for unit testing a simple `MyStack` C++ class.

## Project Structure

- `include/MyStack.h`: Header file for the `MyStack` class.
- `src/MyStack.cpp`: Implementation file for the `MyStack` class.
- `src/myUnitTests.cpp`: Contains the Google Test unit tests for `MyStack`.
- `CMakeLists.txt`: CMake build script for compiling the project and tests.

## MyStack Class

The `MyStack` class is a basic integer stack implementation with the following methods:

- `void push(int data)`: Adds an element to the top of the stack.
- `int pop()`: Removes and returns the top element from the stack. Throws `std::runtime_error` if the stack is empty.
- `bool isEmpty()`: Returns `true` if the stack is empty, `false` otherwise.
- `size_t size()`: Returns the number of elements in the stack.
- `std::string toString()`: Returns a string representation of the stack contents.

## Google Test Basics

Google Test is a powerful C++ unit testing framework. Here are some key concepts demonstrated in `src/myUnitTests.cpp`:

### Test Fixtures (`TEST_F` and `MyStackTest`)

For tests that share common setup/teardown logic or objects, Google Test allows you to define a **test fixture**. In this project, `MyStackTest` is a fixture that initializes a `MyStack` object with two elements (`10` and `20`) before each test (`SetUp()` method) and cleans up afterwards (`TearDown()` method).

- `TEST_F(FixtureName, TestCaseName)`: Used for tests that use a test fixture.
- `SetUp()`: Called before each test in the fixture.
- `TearDown()`: Called after each test in the fixture.

### Basic Tests (`TEST`)

For simpler tests that don't require a fixture, you can use the `TEST` macro:

- `TEST(TestSuiteName, TestCaseName)`: Defines an individual test.

### Assertions

Assertions are used to check conditions within your tests. Google Test provides two types of assertions:

- **`ASSERT_*` macros**: Fatal assertions. If they fail, the current function (and thus the current test) immediately aborts.
- **`EXPECT_*` macros**: Non-fatal assertions. If they fail, the test continues to run, allowing multiple failures to be reported within a single test.

It's generally recommended to use `EXPECT_*` when you want to continue the test even after a failure to find more issues, and `ASSERT_*` when a failure makes subsequent checks meaningless.

#### Common Assertions Demonstrated:

- `EXPECT_TRUE(condition)` / `ASSERT_TRUE(condition)`: Checks if a condition is true.
- `EXPECT_FALSE(condition)` / `ASSERT_FALSE(condition)`: Checks if a condition is false.
- `EXPECT_EQ(expected, actual)` / `ASSERT_EQ(expected, actual)`: Checks if two values are equal.
- `EXPECT_NE(val1, val2)` / `ASSERT_NE(val1, val2)`: Checks if two values are not equal.
- `EXPECT_GT(val1, val2)` / `ASSERT_GT(val1, val2)`: Checks if `val1` is greater than `val2`.
- `EXPECT_LT(val1, val2)` / `ASSERT_LT(val1, val2)`: Checks if `val1` is less than `val2`.
- `EXPECT_THROW(statement, exception_type)` / `ASSERT_THROW(statement, exception_type)`: Checks if a statement throws an exception of a specific type.
- `EXPECT_FLOAT_EQ(expected, actual)` / `ASSERT_FLOAT_EQ(expected, actual)`: Checks if two float values are nearly equal.
- `EXPECT_DOUBLE_EQ(expected, actual)` / `ASSERT_DOUBLE_EQ(expected, actual)`: Checks if two double values are nearly equal.
- `EXPECT_NEAR(val1, val2, abs_error)` / `ASSERT_NEAR(val1, val2, abs_error)`: Checks if `val1` is approximately equal to `val2` (within `abs_error`).
- `EXPECT_STREQ(expected_str, actual_str)` / `ASSERT_STREQ(expected_str, actual_str)`: Checks if two C-style strings are equal.
- `EXPECT_STRNE(str1, str2)` / `ASSERT_STRNE(str1, str2)`: Checks if two C-style strings are not equal.
- `EXPECT_STRCASEEQ(expected_str, actual_str)` / `ASSERT_STRCASEEQ(expected_str, actual_str)`: Checks if two C-style strings are equal, ignoring case.

### Custom Failure Messages

You can add custom messages to assertions using the `<<` operator:

```cpp
EXPECT_TRUE(val == 28) << "val somehow is not equal to 28";
```

## Building and Running the Tests

This project uses CMake to manage the build process. Follow these steps to build and run the tests:

1.  **Create a build directory (if not already present):**
    ```bash
    mkdir build
    cd build
    ```

2.  **Configure CMake:**
    ```bash
    cmake ..
    ```
    This command configures the project and finds Google Test. If Google Test is not found, you might need to install it or provide its path.

3.  **Build the project:**
    ```bash
    cmake --build .
    ```
    This will compile the `MyStack` library and the `myUnitTests` executable.

4.  **Run the tests:**
    ```bash
    ./bin/myUnitTests
    ```
    Or, if you are in the `build` directory, you can also use:
    ```bash
    ctest
    ```
    `ctest` will discover and run all tests defined in your CMake project.

## CMakeLists.txt Explanation

- `add_subdirectory(googletest)`: Includes the Google Test source directory (assuming it's a submodule or copied).
- `include_directories(include)`: Adds the `include` directory for `MyStack.h`.
- `add_library(MyStack_lib src/MyStack.cpp)`: Creates a static library for `MyStack`.
- `add_executable(myUnitTests src/myUnitTests.cpp)`: Creates the test executable.
- `target_link_libraries(myUnitTests MyStack_lib GTest::gtest_main)`: Links the test executable with `MyStack` and Google Test libraries.

By following these steps, you can compile and execute the unit tests for the `MyStack` class using the Google Test framework.