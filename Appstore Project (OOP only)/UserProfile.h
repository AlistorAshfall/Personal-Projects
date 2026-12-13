#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "Wallet.h"
#include "HistoryManager.h"
#include <cctype>

class UserProfile {
    char username[50];
    char email[50];
    int  totalPurchases;
    static int totalUsers;   // static: counts all profiles created

    bool isValidUsername(const char* name) const;
    bool isValidEmail(const char* mail)    const;

public:
    UserProfile();
    UserProfile(const UserProfile& other);  // copy constructor

    void createProfile();
    void showProfile(Wallet& wallet) const;

    const char* getUsername()       const;
    const char* getEmail()          const;
    int         getTotalPurchases() const;
    static int  getTotalUsers();

    void incrementPurchases();

    bool operator==(const UserProfile& o) const;

    friend ostream& operator<<(ostream& out, const UserProfile& u);
    friend istream& operator>>(istream& in,  UserProfile& u);
};
