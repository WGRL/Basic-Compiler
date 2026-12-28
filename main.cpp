#include "assembler.hpp"
#include "headers/lexer.hpp"
#include "headers/parser.hpp"
#include "read_code.hpp"
#include <iostream>
#include <memory>
#include <string>

using namespace std;

void printTreeHelper(const std::shared_ptr<Node> &node, int depth = 0) {
  if (!node)
    return;

  std::string indent(depth * 4, ' ');

  std::cout << indent << "Token: " << static_cast<int>(node->token)

            << ", Value: \"" << node->value << "\"" << std::endl;

  if (node->left) {
    std::cout << indent << "  L->" << std::endl;
    printTreeHelper(node->left, depth + 1);
  }
  if (node->right) {
    std::cout << indent << "  R->" << std::endl;
    printTreeHelper(node->right, depth + 1);
  }
}

void printTree(std::shared_ptr<Node> node) {
  if (!node) {
    std::cout << "(pusty wezel)" << std::endl;
    return;
  }

  std::shared_ptr<Node> current = node;
  while (true) {
    std::shared_ptr<Node> p = current->parent.lock();
    if (!p)
      break;
    current = p;
  }

  printTreeHelper(current);
}

int main(int argc, char **argv) {
  if (argc < 2)
    throw runtime_error("no code file provided\n");
  string code = argv[1];
  code = read_code(code);

  Lexer lex;
  auto tokens = lex.tokenize(code);

  for (auto x : tokens) {
    for (auto y : x) {
      cout << static_cast<int>(y.first) << " " << y.second << "\n";
    }
  }

  Parser parser;
  parser.parse(tokens);

  // for (auto &line : parser.lines)
  //   printTree(line);

  Assembler assembler;
  assembler.assembly(parser.lines);

  return 0;
}
