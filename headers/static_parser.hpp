#pragma once

#include "token_types.hpp"
#include <error.h>
#include <iostream>
#include <vector>

class StaticParser {
private:
  int counter = 0;
  std::vector<std::pair<TokenTypes, std::string>> line;

public:
  StaticParser(std::vector<std::pair<TokenTypes, std::string>> line) {
    this->line = line;
  }
  bool check(TokenTypes token);
  const std::pair<TokenTypes, std::string> &
  expect(std::initializer_list<TokenTypes> token_list);
};
