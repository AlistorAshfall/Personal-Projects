#include "PaymentMethod.h"

PaymentMethod::PaymentMethod(const char* name) { strcpy(methodName, name); }
PaymentMethod::PaymentMethod(const PaymentMethod& other) { strcpy(methodName, other.methodName); }
const char* PaymentMethod::getName() const { return methodName; }

ostream& operator<<(ostream& out, const PaymentMethod& pm) {
    out << pm.methodName;
    return out;
}

// ---- JazzCash ----
JazzCash::JazzCash() : PaymentMethod("JazzCash") {}
bool JazzCash::authenticate(const char* acc, const char* pass) {
    return strlen(acc) >= 4 && strlen(pass) >= 4;
}
void JazzCash::displayInfo() const {
    cout << "JazzCash Mobile Wallet - Fast & Secure\n";
}

// ---- EasyPaisa ----
EasyPaisa::EasyPaisa() : PaymentMethod("EasyPaisa") {}
bool EasyPaisa::authenticate(const char* acc, const char* pass) {
    return strlen(acc) >= 4 && strlen(pass) >= 4;
}
void EasyPaisa::displayInfo() const {
    cout << "EasyPaisa Mobile Wallet - Convenient Payment\n";
}

// ---- BankAccount ----
BankAccount::BankAccount() : PaymentMethod("Bank Account") {}
bool BankAccount::authenticate(const char* acc, const char* pass) {
    return strlen(acc) >= 6 && strlen(pass) >= 6;
}
void BankAccount::displayInfo() const {
    cout << "Bank Account Transfer - Secure Banking\n";
}
