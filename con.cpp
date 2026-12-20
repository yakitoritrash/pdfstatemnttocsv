#include <fstream>
#include <iostream>
#include <string>
#include <regex>

int main() {
  std::ifstream file("stattocsvdec.txt");
  if (!file) {
    std::cerr << "Could not open file\n";
    return 1;
  }

  std::string line;
  std::regex pat(R"(\s\s\d{2}\s[A-Z][a-z]{2}\s'\d{2})");
  while (std::getline(file, line)) {
    if (std::regex_match(line.substr(0, 12), pat)) {
        std::cout << line << '\n';
      }
  }

}
