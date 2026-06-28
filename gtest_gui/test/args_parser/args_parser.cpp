#include "args_parser.hpp"

#include <cstdlib>

namespace args_parser {

namespace {

bool startsWith(const std::string& text, const std::string& prefix) {
  return text.rfind(prefix, 0) == 0;
}

bool parseIntOptionText(const std::string& arg, const std::string& key, int* out) {
  const std::string prefix = "--" + key + "=";
  if (!startsWith(arg, prefix)) {
    return false;
  }

  const char* value = arg.c_str() + prefix.size();
  char* end = nullptr;
  const long parsed = std::strtol(value, &end, 10);
  if (end == value || *end != '\0') {
    return false;
  }

  *out = static_cast<int>(parsed);
  return true;
}

bool parseStringOptionText(const std::string& arg, const std::string& key, std::string* out) {
  const std::string prefix = "--" + key + "=";
  if (!startsWith(arg, prefix)) {
    return false;
  }

  const std::string value = arg.substr(prefix.size());
  if (value.empty()) {
    return false;
  }

  *out = value;
  return true;
}

}  // namespace

ArgsParser::ArgsParser(int argc, char** argv) {
  args_.reserve(static_cast<size_t>(argc));
  for (int i = 0; i < argc; ++i) {
    args_.emplace_back(argv[i]);
  }
}

bool ArgsParser::readIntOption(const std::string& key, int* out) const {
  for (const std::string& arg : args_) {
    if (parseIntOptionText(arg, key, out)) {
      return true;
    }
  }

  return false;
}

bool ArgsParser::readStringOption(const std::string& key, std::string* out) const {
  for (const std::string& arg : args_) {
    if (parseStringOptionText(arg, key, out)) {
      return true;
    }
  }

  return false;
}

}  // namespace args_parser
