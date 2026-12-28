#include "../headers/read_code.hpp"

using namespace std;

string read_code(string file_name) {
  ifstream f(file_name);
  if (!f.is_open()) {
    throw runtime_error("Error opening the file!");
  }

  string s;
  string ans = "";
  while (std::getline(f, s))
    ans += s;
  f.close();

  return ans;
}
