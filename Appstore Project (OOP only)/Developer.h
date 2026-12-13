#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Developer {
    char devName[50];
    char email[50];
    static int totalDevelopers;   // static member
public:
    Developer(const char* name = "Unknown", const char* mail = "unknown@dev.com");
    Developer(const Developer& other);
    ~Developer();

    const char* getName()  const;
    const char* getEmail() const;
    void setName(const char* name);
    void setEmail(const char* mail);
    void display() const;

    static int getTotalDevelopers();

    bool operator==(const Developer& o) const;

    friend ostream& operator<<(ostream& out, const Developer& d);
    friend istream& operator>>(istream& in,  Developer& d);
};
