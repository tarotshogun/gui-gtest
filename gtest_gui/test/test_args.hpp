#ifndef TEST_ARGS_HPP
#define TEST_ARGS_HPP

#include <string>

namespace test_args
{

    struct Inputs
    {
        int a;
        int b;
        int expected;
        std::string yaml_path;
    };

    const Inputs &inputs();

} // namespace test_args

#endif
