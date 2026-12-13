#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

// Abstract base class
class PaymentMethod {
protected:
    char methodName[30];
public:
    PaymentMethod(const char* name = "Generic");
    PaymentMethod(const PaymentMethod& other);
    virtual ~PaymentMethod() {}

    virtual bool authenticate(const char* acc, const char* pass) = 0;
    virtual void displayInfo() const = 0;
    const char* getName() const;

    friend ostream& operator<<(ostream& out, const PaymentMethod& pm);
};

// ---- JazzCash ----
class JazzCash : public PaymentMethod {
public:
    JazzCash();
    bool authenticate(const char* acc, const char* pass) override;
    void displayInfo() const override;
};

// ---- EasyPaisa ----
class EasyPaisa : public PaymentMethod {
public:
    EasyPaisa();
    bool authenticate(const char* acc, const char* pass) override;
    void displayInfo() const override;
};

// ---- BankAccount ----
class BankAccount : public PaymentMethod {
public:
    BankAccount();
    bool authenticate(const char* acc, const char* pass) override;
    void displayInfo() const override;
};
