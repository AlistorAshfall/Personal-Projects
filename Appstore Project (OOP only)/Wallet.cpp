#include "Wallet.h"
#include <cstdio>
#include <cstring>

double Wallet::totalMoneyInSystem = 0.0;

Wallet::Wallet(const char* user) : balance(2000) {
    strcpy(username, user);
    load();
    totalMoneyInSystem += balance;
}

Wallet::Wallet(const Wallet& other) : balance(other.balance) {
    strcpy(username, other.username);   // deep copy (char array)
}


Wallet& Wallet::operator=(const Wallet& other) {
    if (this != &other) {
        balance = other.balance;
        strcpy(username, other.username);
    }
    return *this;
}

Wallet::~Wallet() {}

void Wallet::load() {
    fstream f("wallet.txt", ios::in);
    if (!f) { balance = 2000; return; }
    char line[200]; bool found = false;
    while (f.getline(line, 200)) {
        char user[50]; double bal;
        if (sscanf(line, "USERNAME:%[^|]|BALANCE:%lf", user, &bal) == 2) {
            if (strcmp(user, username) == 0) { balance = bal; found = true; break; }
        }
    }
    f.close();
    if (!found) balance = 2000;
}

void Wallet::save() {
    fstream f("wallet.txt", ios::in);
    fstream temp("temp_wallet.txt", ios::out);
    if (!temp) { cerr << "Error creating temp_wallet.txt\n"; return; }
    char line[200]; bool updated = false;
    if (f) {
        while (f.getline(line, 200)) {
            char user[50]; double bal;
            if (sscanf(line, "USERNAME:%[^|]|BALANCE:%lf", user, &bal) == 2) {
                if (strcmp(user, username) != 0) temp << line << "\n";
                else { temp << "USERNAME:" << username << "|BALANCE:" << balance << "\n"; updated = true; }
            }
        }
        f.close();
    }
    if (!updated) temp << "USERNAME:" << username << "|BALANCE:" << balance << "\n";
    temp.close();
    remove("wallet.txt");
    rename("temp_wallet.txt", "wallet.txt");
}

bool Wallet::pay(double amount) {
    if (balance >= amount) {
        balance -= amount;
        totalMoneyInSystem -= amount;
        save();
        return true;
    }
    return false;
}

void Wallet::show() const {
    cout << "\n========================================\n";
    cout << "       WALLET BALANCE OVERVIEW         \n";
    cout << "========================================\n";
    cout << "User   : " << username << "\n";
    cout << "Balance: Rs." << balance << "\n";
    cout << "========================================\n";
}

double      Wallet::getBalance()       const { return balance;  }
const char* Wallet::getUsername()      const { return username; }
double      Wallet::getTotalMoneyInSystem()  { return totalMoneyInSystem; }

void Wallet::addBalanceAdvanced() {
    int method; char accNo[50], password[50]; double amt;
    PaymentMethod* pm[3];
    pm[0] = new JazzCash();
    pm[1] = new EasyPaisa();
    pm[2] = new BankAccount();

    cout << "\n========== ADD BALANCE ==========\n";
    cout << "1. JazzCash\n2. EasyPaisa\n3. Bank Account\n";
    cout << "Choose Payment Method: ";
    if (!(cin >> method) || method < 1 || method > 3) {
        cerr << "Invalid input!\n";
        cin.clear(); cin.ignore(10000, '\n');
        for (int i = 0; i < 3; i++) delete pm[i];
        return;
    }
    cin.ignore(10000, '\n');

    pm[method-1]->displayInfo();
    cout << "Enter Account Number: "; cin.getline(accNo, 50);
    cout << "Enter Password: ";       cin.getline(password, 50);

    if (!pm[method-1]->authenticate(accNo, password)) {
        cerr << "Authentication Failed!\n";
        for (int i = 0; i < 3; i++) delete pm[i];
        return;
    }
    cout << "Enter Amount to Add: ";
    if (!(cin >> amt) || amt <= 0) {
        cerr << "Invalid amount!\n";
        cin.clear(); cin.ignore(10000, '\n');
        for (int i = 0; i < 3; i++) delete pm[i];
        return;
    }
    cin.ignore(10000, '\n');

    balance += amt;
    totalMoneyInSystem += amt;
    save();
    cout << "\n*** SUCCESS ***\n";
    cout << "Rs." << amt << " added via " << *pm[method-1] << "\n";
    cout << "Updated Balance: Rs." << balance << "\n";
    for (int i = 0; i < 3; i++) delete pm[i];
}

Wallet Wallet::operator+(double amount) const {
    Wallet tmp(*this); tmp.balance += amount; return tmp;
}
Wallet& Wallet::operator+=(double amount) { balance += amount; save(); return *this; }
Wallet Wallet::operator-(double amount) const {
    Wallet tmp(*this);
    tmp.balance = (tmp.balance >= amount) ? tmp.balance - amount : 0;
    return tmp;
}

bool Wallet::operator>=(const Wallet& o) const { return balance >= o.balance; }
bool Wallet::operator<=(const Wallet& o) const { return balance <= o.balance; }
bool Wallet::operator==(const Wallet& o) const { return balance == o.balance; }

ostream& operator<<(ostream& out, const Wallet& w) {
    out << w.username << " | Rs." << w.balance;
    return out;
}
