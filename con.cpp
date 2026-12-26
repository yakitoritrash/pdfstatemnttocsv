#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <regex>
#include <cmath>

struct Transaction {
  std::string date;
  std::string details;
  std::string ref;
  std::string amount;
  std::string balance;
};
std::map<std::string, std::string> Months = {
  {"Jan", "1"},
  {"Feb", "2"},
  {"Mar", "3"},
  {"Apr", "4"},
  {"May", "5"},
  {"Jun", "6"},
  {"Jul", "7"},
  {"Aug", "8"},
  {"Sep", "9"},
  {"Oct", "10"},
  {"Nov", "11"},
  {"Dec", "12"},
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
  return ret1;
}


bool correctbalances(const std::vector<Transaction>& all_transactions) {
  bool ret = true;
  for (size_t i = 1; i < all_transactions.size(); i++) {
    double expected = parseMoney(all_transactions[i - 1].balance) + parseMoney(all_transactions[i].amount);
    double actual = parseMoney(all_transactions[i].balance);

    if (std::abs(actual - expected) > 0.0005) {
      ret = false;
    }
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

  /*for (int i = 0; i < all_transactions.size(); i++) {
    if (correctbalances(all_transactions)) {
      std::cout << i<< ".\t" << all_transactions[i].date << " | " << all_transactions[i].details << " | " << all_transactions[i].ref << " | " << all_transactions[i].amount << " | " << all_transactions[i].balance << "\n";
      }
  }*/


  for (Transaction trans: all_transactions) {
    std::string TempDate;
    std::regex mon(R"([A-Z][a-z]{2})");
    std::regex year(R"('(\d{2}))");
    std::regex day(R"('^ (d{2}))");
    std::smatch ear;
    std::smatch month;
    std::smatch da;
    if (std::regex_match(trans.date, ear, year)) {
      TempDate.append("20");
      TempDate.append(ear[1]);
      TempDate.append("-");
    }
    if (std::regex_match(trans.date, month, mon)) {
      TempDate.append(Months[month[0]]);
      TempDate.append("-");
    }
    if (std::regex_match(trans.date, da, day)) {
      TempDate.append(da[1]);
      TempDate.append("-");
    }
    std::cout << TempDate << "\n";
  }
}

