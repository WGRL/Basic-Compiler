#pragma once

#include "node.hpp"
#include <iostream>
#include <memory>

class AstTree {
private:
public:
  static void add_linear(std::shared_ptr<Node> base,
                         std::shared_ptr<Node> to_add);
  static void add_recursive(std::shared_ptr<Node> base,
                            std::shared_ptr<Node> to_add);
  static Node eat_num(std::shared_ptr<Node> base);
};
