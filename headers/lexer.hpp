#pragma once

#include "ast_tree.hpp"
#include "token_types.hpp"
#include <iostream>
#include <regex>
#include <string>
#include <vector>

class Lexer {
private:
  std::vector<AstTree> ast_all;

  std::vector<std::string> split(std::string text);
  std::pair<TokenTypes, std::string> get_token(std::string input);

public:
  std::vector<std::vector<std::pair<TokenTypes, std::string>>>
  tokenize(std::string text);
};
