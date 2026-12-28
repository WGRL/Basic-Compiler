#include "../headers/parser.hpp"

#define token_type line[i].first
#define token_val line[i].second
#define token_type_e element.first
#define token_val_e element.second

using namespace std;

static void printTreeHelper(const std::shared_ptr<Node> &node, int depth = 0) {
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

static void printTree(std::shared_ptr<Node> node) {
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

void Parser::parse_val(shared_ptr<Node> &base,
                       std::pair<TokenTypes, std::string> element) {
  auto num_node = std::make_shared<Node>();

  if (base != nullptr) {
    num_node->token = token_type_e;
    num_node->value = token_val_e;

    if (base->left == nullptr)
      base->left = num_node;
    else if (base->right == nullptr)
      base->right = num_node;
    else
      cout << "wrong token: " << token_val_e << endl;
    num_node->parent = base;
  }
}

void Parser::parse_pm(shared_ptr<Node> &base,
                      std::pair<TokenTypes, std::string> element) {
  auto op_node = std::make_shared<Node>();
  std::shared_ptr<Node> number_node = base;

  op_node->token = token_type_e;
  op_node->value = token_val_e;

  if (base->token == TokenTypes::TP_NONE) {
    base->token = op_node->token;
    base->value = op_node->value;
    return;
  }

  if (parse_values.at(base->token) > parse_values.at(token_type_e)) {
    parse_md(base, element);
    return;
  }

  while (true) {
    std::shared_ptr<Node> p = base->parent.lock();
    if (!p || parse_values.at(p->token) > parse_values.at(token_type_e))
      break;
    base = p;
  }

  if (base->parent.lock() != nullptr) {
    op_node->parent = base->parent;
    base->parent.lock()->right = op_node;
  }
  base->parent = op_node;
  op_node->left = std::move(base);

  base = std::move(op_node);
}

void Parser::parse_for(
    shared_ptr<Node> &base,
    const std::vector<std::pair<TokenTypes, std::string>> &line) {

  if (line.size() != 6) {
    throw runtime_error("wrong for line\n");
  }

  auto start_node = std::make_shared<Node>();
  start_node->parent = base;

  auto end_node = std::make_shared<Node>();
  end_node->parent = base;

  auto start_left = std::make_shared<Node>();
  start_left->parent = start_node;
  start_node->left = start_left;

  auto start_right = std::make_shared<Node>();
  start_right->parent = start_node;
  start_node->right = start_right;

  auto static_parser = StaticParser(line);
  static_parser.expect({TokenTypes::KEY_FOR});
  auto start_left_tk = static_parser.expect({TokenTypes::TP_NAME});
  auto start_node_tk = static_parser.expect({TokenTypes::OP_EQ});
  auto start_right_tk =
      static_parser.expect({TokenTypes::TP_NUMBER, TokenTypes::TP_NAME});
  static_parser.expect({TokenTypes::KEY_TO});
  auto end_node_tk =
      static_parser.expect({TokenTypes::TP_NUMBER, TokenTypes::TP_NAME});

  start_node->token = TokenTypes::OP_EQ;
  start_left->token = start_left_tk.first;
  start_left->value = start_left_tk.second;

  start_right->token = start_right_tk.first;
  start_right->value = start_right_tk.second;

  end_node->token = end_node_tk.first;
  end_node->value = end_node_tk.second;
  base->token = line[0].first;
  base->value = line[0].second;

  base->left = start_node;
  base->right = end_node;

  base = base->right;
}

void Parser::parse_md(shared_ptr<Node> &base,
                      const std::pair<TokenTypes, std::string> &element) {
  auto op_node = std::make_shared<Node>();
  op_node->token = token_type_e;
  op_node->value = token_val_e;

  if (base->token == TokenTypes::TP_NONE) {
    base->token = token_type_e;
    base->value = token_val_e;
    return;
  }

  int base_prio = parse_values.at(base->token);
  int op_prio = parse_values.at(token_type_e);
  bool right_assoc =
      token_type_e == TokenTypes::OP_HAT || token_type_e == TokenTypes::OP_NEG;
  if (base_prio < op_prio || (base_prio == op_prio && !right_assoc)) {
    parse_pm(base, element);
    return;
  }
  op_node->parent = base;

  op_node->left = base->right;
  if (op_node->left) {
    op_node->left->parent = op_node;
  }

  base->right = (op_node);
  base = op_node;
}

void Parser::parse_paren_open(shared_ptr<Node> &base) {
  auto paren = std::make_shared<Node>();
  paren->token = TokenTypes::OP_PARENT_OPEN;
  paren->value = "(";
  paren->parent = base;

  auto inner = std::make_shared<Node>();
  inner->parent = paren;
  paren->right = inner;

  if (base->left == nullptr)
    base->left = paren;
  else if (base->right == nullptr)
    base->right = paren;
  else
    throw runtime_error("unexpected (\n");

  base = inner;
}

void Parser::parse_paren_close(shared_ptr<Node> &base) {
  auto paren = base;
  while (paren && paren->token != TokenTypes::OP_PARENT_OPEN)
    paren = paren->parent.lock();
  if (!paren)
    throw runtime_error("unmatched )\n");

  auto inner = paren->right;
  if (inner->token == TokenTypes::TP_NONE)
    inner = inner->left;
  if (!inner)
    throw runtime_error("empty ()\n");

  auto parent = paren->parent.lock();
  if (parent->left == paren)
    parent->left = inner;
  else
    parent->right = inner;
  inner->parent = parent;

  base = parent;
}

void Parser::parse_print(shared_ptr<Node> &base,
                         const std::pair<TokenTypes, std::string> element) {
  auto empty_node = std::make_shared<Node>();
  empty_node->token = TokenTypes::TP_RESTRICTED;
  empty_node->parent = base;

  auto right = std::make_shared<Node>();
  right->parent = base;

  base->token = token_type_e;
  base->value = token_val_e;
  base->left = empty_node;
  base->right = right;

  base = base->right;
}

void Parser::parse_goto(
    std::shared_ptr<Node> &base,
    const std::vector<std::pair<TokenTypes, std::string>> &line) {
  if (line.size() != 2)
    throw runtime_error("wrong goto line\n");
  auto target_node = std::make_shared<Node>();
  target_node->parent = base;

  auto static_parser = StaticParser(line);
  static_parser.expect({TokenTypes::KEY_GOTO, TokenTypes::KEY_LABEL});
  auto target_tk =
      static_parser.expect({TokenTypes::TP_NAME, TokenTypes::TP_NUMBER});

  target_node->token = target_tk.first;
  target_node->value = target_tk.second;

  base->token = line[0].first;
  base->value = line[0].second;
  base->left = target_node;
}

void Parser::parse_let(
    shared_ptr<Node> &base,
    const std::vector<std::pair<TokenTypes, std::string>> &line) {
  if (line.size() < 3)
    throw runtime_error("incorrect let statemant");

  auto var_node = std::make_shared<Node>();
  var_node->parent = base;

  auto right = std::make_shared<Node>();
  right->parent = base;

  auto static_parser = StaticParser(line);

  static_parser.expect({TokenTypes::KEY_LET});
  auto var_tk = static_parser.expect({TokenTypes::TP_NAME});
  static_parser.expect({TokenTypes::OP_EQ});

  var_node->token = var_tk.first;
  var_node->value = var_tk.second;

  base->token = line[0].first;
  base->value = line[0].second;
  base->left = var_node;
  base->right = right;

  base = base->right;
}

// checks that values and operators alternate (no 1 2 + 3)
void Parser::check_expression(
    const std::vector<std::pair<TokenTypes, std::string>> &line, size_t start,
    bool allow_list) {
  bool expect_value = true;
  bool can_be_empty = allow_list; // "PRINT", "PRINT A;"
  int depth = 0;

  for (size_t i = start; i < line.size(); i++) {
    bool starts_item = can_be_empty;
    can_be_empty = false;

    switch (token_type) {
    case TokenTypes::TP_NUMBER:
    case TokenTypes::TP_NAME:
      if (!expect_value)
        throw runtime_error("missing operator before " + token_val + "\n");
      expect_value = false;
      break;

    case TokenTypes::OP_PARENT_OPEN:
      if (!expect_value)
        throw runtime_error("missing operator before (\n");
      depth++;
      break;

    case TokenTypes::OP_PARENT_CLOSE:
      if (expect_value)
        throw runtime_error("missing value before )\n");
      depth--;
      break;

    case TokenTypes::OP_MINUS: // also unary
      expect_value = true;
      break;

    case TokenTypes::OP_PLUS:
    case TokenTypes::OP_MUL:
    case TokenTypes::OP_DIV:
    case TokenTypes::OP_HAT:
    case TokenTypes::OP_EQ:
    case TokenTypes::OP_LESS:
    case TokenTypes::OP_GREATER:
    case TokenTypes::OP_LESS_EQ:
    case TokenTypes::OP_GREATER_EQ:
    case TokenTypes::OP_NOT_EQ:
      if (expect_value)
        throw runtime_error("missing value before " + token_val + "\n");
      expect_value = true;
      break;

    case TokenTypes::OP_SEM:
    case TokenTypes::OP_COM:
      if (!allow_list || depth != 0 || (expect_value && !starts_item))
        throw runtime_error("unexpected " + token_val + "\n");
      expect_value = true;
      can_be_empty = true;
      break;

    default:
      throw runtime_error("unexpected token in expression: " + token_val +
                          "\n");
    }
  }

  if (expect_value && !can_be_empty)
    throw runtime_error("missing value at the end of expression\n");
}

void Parser::tokenize_line(
    std::vector<std::pair<TokenTypes, std::string>> line) {

  for (int i = 0; i < line.size(); i++) {
    switch (token_type) {
    case TokenTypes::KEY_LET: {
      parse_let(base, line);
      check_expression(line, 3, false);
      i += 2;
      break;
    }
    case TokenTypes::KEY_PRINT: {
      if (i != 0)
        throw runtime_error("print statement is not first token\n");
      check_expression(line, 1, true);
      parse_print(base, line[i]);

      break;
    }
    case TokenTypes::KEY_FOR: {
      parse_for(base, line);
      i += 6;

      break;
    }
    case TokenTypes::KEY_NEXT:
    case TokenTypes::KEY_BEGIN:
    case TokenTypes::KEY_END: {
      base->token = token_type;
      break;
    }
    case TokenTypes::KEY_GOTO:
    case TokenTypes::KEY_LABEL: {
      parse_goto(base, line);
      i += 1;
      break;
    }
    case TokenTypes::OP_MUL:
    case TokenTypes::OP_DIV:
    case TokenTypes::OP_HAT: {
      parse_md(base, line[i]);
      break;
    }
    case TokenTypes::OP_MINUS:
      // unary minus: no value / ")" before it -> 0 NEG x
      if (i == 0 || (line[i - 1].first != TokenTypes::TP_NUMBER &&
                     line[i - 1].first != TokenTypes::TP_NAME &&
                     line[i - 1].first != TokenTypes::OP_PARENT_CLOSE)) {
        parse_val(base, {TokenTypes::TP_NUMBER, "0"});
        parse_md(base, {TokenTypes::OP_NEG, "-"});
        break;
      }
      [[fallthrough]];
    case TokenTypes::OP_PLUS:
    case TokenTypes::OP_EQ:
    case TokenTypes::OP_LESS:
    case TokenTypes::OP_GREATER:
    case TokenTypes::OP_LESS_EQ:
    case TokenTypes::OP_GREATER_EQ:
    case TokenTypes::OP_NOT_EQ:
      parse_pm(base, line[i]);
      break;

    case TokenTypes::OP_PARENT_OPEN:
      parse_paren_open(base);
      break;
    case TokenTypes::OP_PARENT_CLOSE:
      parse_paren_close(base);
      break;

    case TokenTypes::TP_NUMBER:
    case TokenTypes::TP_NAME: {
      parse_val(base, line[i]);
      break;
    }

    default:
      break;
    }

    if (root->parent.lock() != nullptr) {
      root = root->parent.lock();
    }

    // cout << endl;
    // // cout << static_cast<int>(line[i].first) << " " << line[i].second <<
    // endl; cout << static_cast<int>(base->token) << " " << base->value <<
    // endl; printTree(base); cout << endl;
  }

  for (auto node = base; node; node = node->parent.lock())
    if (node->token == TokenTypes::OP_PARENT_OPEN)
      throw runtime_error("unmatched (\n");
}

void Parser::parse(vector<vector<pair<TokenTypes, string>>> tokens) {
  for (auto &line : tokens) {
    base = std::make_shared<Node>();
    root = base;
    tokenize_line(line);
    lines.push_back(root);
  }
}
