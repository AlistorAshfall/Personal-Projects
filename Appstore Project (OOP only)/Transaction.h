#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class HistoryManager;   // forward declaration for friend

class Transaction {
    char   username[50];
    char   item[50];
    double amount;
    char   date[30];

    // HistoryManager is a friend — can access private members directly
    friend class HistoryManager;

public:
    Transaction(const char* user = "", const char* i = "", double a = 0,
                const char* d = "2025-01-12");
    Transaction(const Transaction& other);   // copy constructor

    void        save()        const;
    const char* getUsername() const;
    const char* getItem()     const;
    double      getAmount()   const;
    const char* getDate()     const;

    // Arithmetic: combine amounts
    Transaction operator+(const Transaction& o) const;

    // Relational: compare by amount
    bool operator==(const Transaction& o) const;
    bool operator<=(const Transaction& o) const;
    bool operator>=(const Transaction& o) const;

    // Unary
    Transaction& operator--();   // refund (negate amount)

    friend ostream& operator<<(ostream& out, const Transaction& t);
    friend istream& operator>>(istream& in,  Transaction& t);
};
