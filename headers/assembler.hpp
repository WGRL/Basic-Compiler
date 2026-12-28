#pragma once
#include "node.hpp"
#include <vector>

class Assembler {
public:
  void assembly(std::vector<std::shared_ptr<Node>> lines);
};
