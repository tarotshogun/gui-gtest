#ifndef ARGS_PARSER_HPP
#define ARGS_PARSER_HPP

#include <string>
#include <vector>

namespace args_parser {

class ArgsParser {
 public:
  ArgsParser(int argc, char** argv);

  // Returns true when --<key>=<int> is found and parsed.
  bool readIntOption(const std::string& key, int* out) const;

  // Returns true when --<key>=<string> is found and parsed.
  bool readStringOption(const std::string& key, std::string* out) const;

 private:
  std::vector<std::string> args_;
};

}  // namespace args_parser

#endif
