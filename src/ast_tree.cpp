#include "../headers/ast_tree.hpp"

using namespace std;

// void AstTree::add_linear(shared_ptr<Node> base, shared_ptr<Node> to_add) {
//   Node base2 = *base;
//   while (parse_values.at(base->token) >= parse_values.at(to_add->token) ||
//          base->parent == nullptr) {
//     base = base->parent;
//   }
//   base->left = base;
//   base->right = to_add;
//   base = std::make_shared<Node>(std::move(base2));
// }
//
// void AstTree::add_recursive(shared_ptr<Node> base, shared_ptr<Node> to_add) {
//   if (base->left == nullptr)
//     base->left = to_add;
//   else if (base->right == nullptr)
//     base->right = to_add;
//   else
//     cout << "add_recursive : no null near node!\n" << endl;
// }

// void AstTree::add_value(shared_ptr<Node> base)

Node AstTree::eat_num(std::shared_ptr<Node> base) {
  Node node;

  return node;
}
