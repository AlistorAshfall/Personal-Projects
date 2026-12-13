#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "PaymentMethod.h"
#include <fstream>

class Wallet {
    double balance;
    char   username[50];
    static double totalMoneyInSystem;  // static: sum across all wallets

    void load();
    void save();

public:
    Wallet(const char* user = "");
    Wallet(const Wallet& other);   // copy constructor
    Wallet& operator=(const Wallet& other);  // assignment operator
    ~Wallet();

    bool   pay(double amount);
    void   show()               const;
    double getBalance()         const;
    const char* getUsername()   const;

    static double getTotalMoneyInSystem();

    void addBalanceAdvanced();

    // Arithmetic operators
    Wallet  operator+(double amount) const;
    Wallet& operator+=(double amount);
    Wallet  operator-(double amount) const;

    // Relational
    bool operator>=(const Wallet& o) const;
    bool operator<=(const Wallet& o) const;
    bool operator==(const Wallet& o) const;

    friend ostream& operator<<(ostream& out, const Wallet& w);
};

// (assignment operator added to silence deprecated-copy warning)
