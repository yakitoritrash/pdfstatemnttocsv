#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <iomanip>

struct Transaction {
  std::string date;
  std::string details;
  std::string ref;
  std::string amount;
  std::string balance;
};

double parseMoney(const std::string& s) {
  std::string a = s;
  const std::string ruppee = "₹";
  const std::string comma = ",";
  if (a.find(ruppee) != std::string::npos) {
    a.erase(a.find(ruppee), ruppee.size());
  }
  while (a.find(comma) != std::string::npos) {
    a.erase(a.find(comma), comma.size());
  }
  double ret1 = std::stod(a);
  //std::cout << std::fixed << std::setprecision(2) << ret1 << "\n";
  return ret1;
}


bool correctbalances(const std::vector<Transaction> all_transactions) {
  bool ret = false;
  for (int i = 1; i < all_transactions.size(); i++) {
    if (parseMoney(all_transactions[i - 1].balance) + parseMoney(all_transactions[i].amount) == parseMoney(all_transactions[i].balance)) {
      ret = true;
    };
  }
  if (ret == false) {
    std::cout << "false";
  }
  if (ret == true) {
    std::cout << "true";
  }
  return ret;
}

int main() {
  std::ifstream file("stattocsvdec.txt");
  if (!file) {
    std::cerr << "Could not open file\n";
    return 1;
  }

  std::vector<Transaction> all_transactions;

  std::string line;
  std::regex re(R"(\s{2}(\d{2}\s[A-Z][a-z]{2}\s'\d{2})\s+(.+?)\s+(\d+)\s+(.+?)\s+(.+))");
  std::regex cont(R"(^ {17}(\S.*)$)");
  std::smatch conti;
  while (std::getline(file, line)) {
    Transaction trans;
    std::smatch m;
    if (std::regex_match(line, m, re)) {
      trans.date = m[1];
      trans.details= m[2];
      trans.ref = m[3];
      trans.amount = m[4];
      trans.balance = m[5];
      all_transactions.push_back(trans);
    } else if (std::regex_match(line,conti, cont)) {
      if (!all_transactions.empty()) {
        all_transactions.back().details.append(conti[1]);
      }
    }
  }



  for (int i = 0; i < all_transactions.size(); i++) {
    std::cout << i<< ".\t" << all_transactions[i].date << " | " << all_transactions[i].details << " | " << all_transactions[i].ref << " | " << all_transactions[i].amount << " | " << all_transactions[i].balance << "\n";
  }

  std::cout << "///////////////////////////////////////////\n";

  double x = parseMoney("₹-70,036.03");
  std::cout << x;
}

