#include "math_utils.hpp"

#include <gtest/gtest.h>

#include <iostream>

#include "test_args.hpp"

TEST(MathUtilsTest, AddsTwoNumbers) {
  const test_args::Inputs& in = test_args::inputs();
  EXPECT_EQ(add(in.a, in.b), in.expected);
  std::cout << "Tested add(" << in.a << ", " << in.b << ") == " << in.expected << std::endl;
}
