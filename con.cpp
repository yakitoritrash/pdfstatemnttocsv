#include <fstream>
#include <iostream>
#include <string>
#include <regex>

int main() {
  typedef struct Transaction {
    std::string date;
    std::string details;
    std::string ref;
    std::string amount;
    std::string balance;
  } Transaction_details;

  std::ifstream file("stattocsvdec.txt");
  if (!file) {
    std::cerr << "Could not open file\n";
    return 1;
  }

  std::vector<Transaction> all_transactions;

  std::string line;
  std::regex re(R"(\s{2}(\d{2}\s[A-Z][a-z]{2}\s'\d{2})\s+(.+?)\s+(\d+)\s+(.+?)\s+(.+))");
  while (std::getline(file, line)) {
    std::smatch m;
    if (std::regex_match(line, re)) {
      if (std::regex_search(line, m, re)) {
        Transaction trans;
        trans.date = m[1];
        trans.details= m[2];
        trans.ref = m[3];
        trans.amount = m[4];
        trans.balance = m[5];
        all_transactions.push_back(trans);
        /*for (int i = 1; i < m.size(); i++) {
          if (i == m.size() - 1) {
            std::cout << m[i];
          } else {
            std::cout << m[i] << " | ";
          }
        }
        std::cout << "\n";
        */
      }
    }
  }
  for (int i = 0; i < all_transactions.size(); i++) {
    std::cout << i<< ".\t" << all_transactions[i].date << " | " << all_transactions[i].details << " | " << all_transactions[i].ref << " | " << all_transactions[i].amount << " | " << all_transactions[i].balance << "\n";
  }
}
