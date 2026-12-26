#include <cstdlib>
#include <cwctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <regex>
#include <cmath>
#include <iomanip>
#include <cctype>

struct Transaction {
  std::string date;
  std::string details;
  std::string ref;
  std::string amount;
  std::string balance;
};

std::map<std::string, std::string> Months = {
  {"Jan", "01"},
  {"Feb", "02"},
  {"Mar", "03"},
  {"Apr", "04"},
  {"May", "05"},
  {"Jun", "06"},
  {"Jul", "07"},
  {"Aug", "08"},
  {"Sep", "09"},
  {"Oct", "10"},
  {"Nov", "11"},
  {"Dec", "12"},
};

std::vector<std::pair<std::string, std::string>> rules = {
  {"interest",   "Interest"},
  {"add funds",  "Transfer"},
  {"instamart",  "Groceries"},
  {"blinkit",    "Groceries"},
  {"zepto",      "Groceries"},
  {"kirana",     "Groceries"},
  {"daily need", "Groceries"},
  {"anaj",       "Groceries"},
  {"bazaar",     "Groceries"},
  {"dairy",      "Groceries"},
  {"swiggy",     "Dining"},
  {"zomato",     "Dining"},
  {"momo",       "Dining"},
  {"burger",     "Dining"},
  {"fast food",  "Dining"},
  {"chai",       "Dining"},
  {"dhani",      "Dining"},
  {"hotel",      "Dining"},
  {"lazeez",     "Dining"},
  {"medical",    "Health"},
  {"chemist",    "Health"},
  {"fitness",    "Gym"},
  {"beer",       "Alcohol"},
  {"wine",       "Alcohol"},
  {"petrol",     "Transit"},
  {"bookmyshow", "Entertainment"},
  {"hennes",     "Shopping"},
  {"snapmint",   "Bills & Fees"},
  {"laundry",    "Bills & Fees"},
  {"shop",     "Groceries"},
};

std::string categorize(const std::string& details) {
  std::string lower_deets;
  for (char c: details) {
    lower_deets.append(1, static_cast<char>(std::towlower(static_cast<unsigned char>(c))));
  }
  for (const std::pair<std::string, std::string>& rule: rules) {
    if (lower_deets.find(rule.first) != std::string::npos) {
      return rule.second;
    }
  }
  return "Misc";
}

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

std::string parseDate(const std::string& s) {
    std::string TempDate;
    static std::regex date(R"((\d{2})\s([A-Z][a-z]{2})\s'(\d{2}))");
    std::smatch d;
    if (std::regex_search(s, d, date)) {
      std::string year = d[3];
      std::string month = Months.at(d[2]);
      std::string day = d[1];
      TempDate.append("20" + year + "-" + month + "-" + day);
    } else {
      std::cerr << "Date couldn't be parsed";
    }
    return TempDate;
}

std::string csvQuote(const std::string& s) {
  std::string res = "\"";
  for (char c: s) {
    if (c == '"') {
      res.append("\"\"");
    } else {
      res.append(1, c);
    }
  }
  res.append("\"");
  return res;
}

void writeRow(Transaction& trans, std::ostream& o) {
    o << parseDate(trans.date) << "," << std::fixed << std::setprecision(2) << parseMoney(trans.amount) << "," << categorize(trans.details) << "," << csvQuote(trans.details) << "," << csvQuote(trans.ref) << "," << "Slice" << "\n";

}
int main() {
  std::ifstream file("stat.txt");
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

  if (!correctbalances(all_transactions)) {
    std::cerr << "THERE IS SOME BALANCE ISSUE" << "\n"; 
    return 1;
  }



  std::ofstream o_file("output.csv");
  if (!o_file) {
    std::cerr << "There was a trouble outputing the file" << "\n";
    return 1;
  }

  o_file << "Date,Amount,Category,Title,Note,Account\n"; 

  for (Transaction& trans: all_transactions) {
    writeRow(trans, o_file);
  }
}

