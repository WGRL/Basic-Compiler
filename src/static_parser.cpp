#include "../headers/static_parser.hpp"

using namespace std;

bool StaticParser::check(TokenTypes token) {
  if (line[counter].first == token)
    return true;
  return false;
}
const pair<TokenTypes, string> &
StaticParser::expect(initializer_list<TokenTypes> token_list) {
  bool found = false;

  for (auto token : token_list) {
    if (check(token)) {
      found = true;
      // cout << line[counter].second << endl;
    }
  }

  if (found) {
    return line[counter++];
  }
  throw runtime_error("unexpected token : " + line[counter].second);
}
