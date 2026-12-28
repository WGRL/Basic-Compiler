#pragma once

#include "ast_tree.hpp"
#include "node.hpp"
#include "static_parser.hpp"
#include "token_types.hpp"
#include <iostream>
#include <string>
#include <vector>

class Parser {
private:
  void tokenize_line(std::vector<std::pair<TokenTypes, std::string>> line);

  void parse_for(std::shared_ptr<Node> &base,
                 const std::vector<std::pair<TokenTypes, std::string>> &line);
  void parse_print(std::shared_ptr<Node> &base,
                   const std::pair<TokenTypes, std::string> element);
  void parse_let(std::shared_ptr<Node> &base,
                 const std::vector<std::pair<TokenTypes, std::string>> &line);
  void parse_md(std::shared_ptr<Node> &base,
                const std::pair<TokenTypes, std::string> &element);
  void parse_pm(std::shared_ptr<Node> &base,
                const std::pair<TokenTypes, std::string> element);
  void parse_val(std::shared_ptr<Node> &base,
                 const std::pair<TokenTypes, std::string> element);
  void parse_paren_open(std::shared_ptr<Node> &base);
  void parse_paren_close(std::shared_ptr<Node> &base);
  void parse_goto(std::shared_ptr<Node> &base,
                  const std::vector<std::pair<TokenTypes, std::string>> &line);
  void check_expression(
      const std::vector<std::pair<TokenTypes, std::string>> &line, size_t start,
      bool allow_list);

public:
  Node base_obj;
  std::shared_ptr<Node> base;
  std::shared_ptr<Node> root;
  std::vector<std::shared_ptr<Node>> lines;

  Parser() {
    base = std::make_shared<Node>(base_obj);
    root = base;
  }

  void
  parse(std::vector<std::vector<std::pair<TokenTypes, std::string>>> tokens);
};
