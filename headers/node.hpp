#pragma once
#include "token_types.hpp"
#include <memory>
#include <string>

class Node {
private:
public:
  TokenTypes token;
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;
  std::weak_ptr<Node> parent;
  std::string value;

  Node() {
    token = TokenTypes::TP_NONE;
    // pointers are automatically nullptr
    // value is automatically ""
  }
};
