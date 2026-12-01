// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

// ADD YOUR TESTS HERE:
TEST(ProcessNumbersTests, EmptyEvenAndOdd) {
    std::istringstream numbers{""};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyOdds) {
    std::istringstream numbers{"5 3 1"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 3 5 \n");
    EXPECT_EQ(evens.str(), "");
}