#include "MyStack.h"
#include "gtest/gtest.h"
#include <stdexcept> // For std::runtime_error

// Test fixture for MyStack to set up common objects
class MyStackTest : public ::testing::Test {
protected:
    MyStack stack;

    void SetUp() override {
        // Code here will be invoked for each test in the suite
        stack.push(10);
        stack.push(20);
    }

    void TearDown() override {
        // Code here will be invoked for each test in the suite
        // (optional: clear stack if needed, though pop handles it)
    }
};

// Test case for an empty stack
TEST_F(MyStackTest, IsEmptyInitially) {
    // stack is initialized with 10, 20 from SetUp
    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(2, stack.size());

    MyStack emptyStack;
    EXPECT_TRUE(emptyStack.isEmpty());
    EXPECT_EQ(0, emptyStack.size());
}

// Test case for peeking at the top element
TEST_F(MyStackTest, PeekElement) {
    EXPECT_EQ(20, stack.peek()); // Top element is 20
    EXPECT_EQ(2, stack.size());  // Size should not change after peek

    stack.pop(); // Pop 20
    EXPECT_EQ(10, stack.peek()); // Top element is now 10
    EXPECT_EQ(1, stack.size());  // Size should not change after peek

    stack.pop(); // Pop 10
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_THROW(stack.peek(), std::runtime_error); // Peeking from empty stack throws
}

// Another test to show stack state is reset by SetUp for each test
TEST_F(MyStackTest, StackResetsForEachTest) {
    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(2, stack.size());
    EXPECT_EQ(20, stack.pop());
    EXPECT_EQ(10, stack.pop());
    EXPECT_TRUE(stack.isEmpty());
}

// Test case for pushing elements
TEST_F(MyStackTest, PushElements) {
    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(2, stack.size());

    stack.push(30);
    EXPECT_EQ(3, stack.size());
    EXPECT_FALSE(stack.isEmpty());
}

// Test case for popping elements and LIFO behavior
TEST_F(MyStackTest, PopElements) {
    EXPECT_EQ(20, stack.pop()); // Popped 20
    EXPECT_EQ(1, stack.size());
    EXPECT_EQ(10, stack.pop()); // Popped 10
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(0, stack.size());
}

// Test case for popping from an empty stack (exception handling)
TEST_F(MyStackTest, PopFromEmptyStackThrowsException) {
    MyStack emptyStack;
    // Expect a std::runtime_error to be thrown
    EXPECT_THROW(emptyStack.pop(), std::runtime_error);

    // Using ASSERT_THROW for fatal assertion
    // ASSERT_THROW(emptyStack.pop(), std::runtime_error);
}

// Test case for size
TEST_F(MyStackTest, SizeIncrementsAndDecrementsCorrectly) {
    MyStack s;
    EXPECT_EQ(0, s.size());
    s.push(1);
    EXPECT_EQ(1, s.size());
    s.push(2);
    EXPECT_EQ(2, s.size());
    s.pop();
    EXPECT_EQ(1, s.size());
    s.pop();
    EXPECT_EQ(0, s.size());
}

// Test case for toString()
TEST_F(MyStackTest, ToStringRepresentation) {
    // Initial stack has 10, 20
    EXPECT_EQ("10 20 ", stack.toString());

    stack.pop(); // Stack now has 10
    EXPECT_EQ("10 ", stack.toString());

    stack.push(50); // Stack now has 10, 50
    EXPECT_EQ("10 50 ", stack.toString());

    MyStack emptyStack;
    EXPECT_EQ("", emptyStack.toString());
}

// Demonstrates how to disable a test. This test will not run.
TEST_F(MyStackTest, DISABLED_DoNotRunThisTest) {
    FAIL() << "This test should not be executed when running normally.";
}

// Demonstrate various assertions
TEST_F(MyStackTest, AssertionExamples) {
    // Value comparisons
    EXPECT_EQ(20, stack.pop()); // stack: 10
    int val = 10;
    ASSERT_EQ(val, stack.pop()); // stack: empty

    // Boolean conditions
    EXPECT_TRUE(stack.isEmpty());
    ASSERT_FALSE(stack.size() > 0);

    // Greater than/Less than
    stack.push(100);
    EXPECT_GT(stack.size(), 0);
    ASSERT_LT(stack.size(), 2);

    // Floating point comparisons (use with caution for exact values due to precision)
    double expected_ratio = 50.0;
    stack.push(100); // stack: 100
    stack.push(200); // stack: 100, 200
    EXPECT_DOUBLE_EQ(expected_ratio, (double)stack.pop() / 4.0); // 200/4 = 50
    EXPECT_NEAR(50.0, (double)stack.pop() / 2.0, 0.001); // 100/2 = 50, within 0.001 delta

    // String comparisons (for C-style strings)
    MyStack s_str;
    s_str.push(1);
    s_str.push(2);
    EXPECT_STREQ("1 2 ", s_str.toString().c_str());
    EXPECT_STRNE("1 2", s_str.toString().c_str()); // Different because of trailing space
    // Case-insensitive string compare (not applicable for numbers, but good to show)
    // EXPECT_STRCASEEQ("hello", "HELLO");
}

// Death Test Example: Verifying program termination
TEST(DeathTest, CriticalErrorExitsProgram) {
    // This test ensures that a specific action causes the program to exit.
    // In real-world scenarios, this would test functions that are expected to abort
    // or exit on critical errors (e.g., failed assertions in debug builds).
    ASSERT_DEATH({
        // Simulate a critical error leading to program termination
        std::cerr << "Simulating critical error and exiting..." << std::endl;
        exit(1);
    }, "Simulating critical error and exiting...");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
