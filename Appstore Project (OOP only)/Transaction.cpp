#include "Transaction.h"
#include <fstream>
#include <cstdio>

Transaction::Transaction(const char* user, const char* i, double a, const char* d) : amount(a) {
    strcpy(username, user);
    strcpy(item, i);
    strcpy(date, d);
}

Transaction::Transaction(const Transaction& other) : amount(other.amount) {
    strcpy(username, other.username);
    strcpy(item, other.item);
    strcpy(date, other.date);
}

void Transaction::save() const {
    fstream f("transactions.txt", ios::app);
    if (!f) { cerr << "Error opening transactions.txt\n"; return; }
    f << "USER:" << username << "|ITEM:" << item
      << "|AMOUNT:" << amount << "|DATE:" << date << "\n";
    f.close();
}

const char* Transaction::getUsername() const { return username; }
const char* Transaction::getItem()     const { return item;     }
double      Transaction::getAmount()   const { return amount;   }
const char* Transaction::getDate()     const { return date;     }

Transaction Transaction::operator+(const Transaction& o) const {
    char combined[50];
    strncpy(combined, item, 48); combined[48] = '\0';
    return Transaction(username, combined, amount + o.amount, date);
}

bool Transaction::operator==(const Transaction& o) const { return amount == o.amount; }
bool Transaction::operator<=(const Transaction& o) const { return amount <= o.amount; }
bool Transaction::operator>=(const Transaction& o) const { return amount >= o.amount; }

Transaction& Transaction::operator--() { amount = 0; return *this; }   // simulate refund

ostream& operator<<(ostream& out, const Transaction& t) {
    out << t.username << " | " << t.item << " | Rs." << t.amount << " | " << t.date;
    return out;
}
istream& operator>>(istream& in, Transaction& t) {
    cout << "Username: "; in.getline(t.username, 50);
    cout << "Item    : "; in.getline(t.item, 50);
    cout << "Amount  : "; in >> t.amount; in.ignore();
    return in;
}
