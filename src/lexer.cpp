#include "../headers/lexer.hpp"

using namespace std;

vector<string> Lexer::split(string text) {
  vector<string> ans = {};
  string line = "";
  size_t text_len = text.length();
  for (int i = 0; i < text_len; i++) {
    if (text[i] != *"\n") {
      line += text[i];
    } else {
      ans.push_back(line);
      line = "";
    }
  }
  if (text_len > 0 && text[text_len - 1] != *"\n") {
    ans.push_back(line);
  }

  return ans;
}

pair<TokenTypes, string> Lexer::get_token(string input) {
  smatch match;
  for (const auto &[name, regex] : TOKEN_SPEC) {
    if (std::regex_search(input, match, regex,
                          std::regex_constants::match_continuous)) {
      return {name, match.str()};
    }
  }
  return pair<TokenTypes, string>(TokenTypes::TP_NONE, input);
}

vector<vector<pair<TokenTypes, string>>> Lexer::tokenize(string text) {
  vector<string> lines = split(text);
  // for (auto x : lines) {
  //   cout << x << endl;
  // }
  vector<vector<pair<TokenTypes, string>>> tokenized_all;
  vector<pair<TokenTypes, string>> tokenized_line;
  pair<TokenTypes, string> token;
  for (auto &line : lines) {
    tokenized_line.clear();
    do {
      token = get_token(line);
      line.erase(0, token.second.length());
      if (token.first != TokenTypes::WHITE_SPACE)
        tokenized_line.push_back(token);
    } while (token.first != TokenTypes::TP_NONE);
    if (!tokenized_line.back().second.empty())
      throw runtime_error("unknown token: " + tokenized_line.back().second);
    tokenized_line.pop_back();

    if (tokenized_line.size() != 0)
      tokenized_all.push_back(tokenized_line);
  }

  return tokenized_all;
}
