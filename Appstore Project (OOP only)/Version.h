#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

class Version {
    int v;
public:
    // Default + parameterized constructor
    Version(int x = 1);
    // Copy constructor
    Version(const Version& other);

    int  get()    const;
    void update();

    // Unary operators
    Version& operator++();       // prefix
    Version  operator++(int);    // postfix
    Version& operator--();
    Version  operator--(int);

    // Relational operators
    bool operator==(const Version& o) const;
    bool operator<=(const Version& o) const;
    bool operator>=(const Version& o) const;

    // Arithmetic
    Version operator+(const Version& o) const;
    Version operator-(const Version& o) const;

    // Stream operators (friend)
    friend ostream& operator<<(ostream& out, const Version& v);
    friend istream& operator>>(istream& in,  Version& v);
};
