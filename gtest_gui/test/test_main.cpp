#include <gtest/gtest.h>

#include "args_parser.hpp"
#include "test_args.hpp"

namespace test_args {

namespace {
Inputs g_inputs{2, 3, 5, ""};
}

const Inputs& inputs() { return g_inputs; }

}  // namespace test_args

namespace {
class RuntimeInputEnvironment : public ::testing::Environment {
 public:
  explicit RuntimeInputEnvironment(test_args::Inputs values) : values_(values) {}

  void SetUp() override {
    // Apply parsed values right before any test runs.
    test_args::g_inputs = values_;
  }

 private:
  test_args::Inputs values_;
};

test_args::Inputs parseCustomArgs(const args_parser::ArgsParser& args) {
  test_args::Inputs parsedInputs = test_args::inputs();
  args.readIntOption("a", &parsedInputs.a);
  args.readIntOption("b", &parsedInputs.b);
  args.readIntOption("expected", &parsedInputs.expected);
  args.readStringOption("yaml", &parsedInputs.yaml_path);
  return parsedInputs;
}

}  // namespace

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);

  // Parse only arguments that remain after Google Test consumed its own flags.
  args_parser::ArgsParser args(argc, argv);
  test_args::Inputs parsedInputs = parseCustomArgs(args);

  ::testing::AddGlobalTestEnvironment(new RuntimeInputEnvironment(parsedInputs));
  return RUN_ALL_TESTS();
}
