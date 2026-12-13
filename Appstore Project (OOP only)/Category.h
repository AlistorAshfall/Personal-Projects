#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Category {
    char categoryName[30];
public:
    // Default constructor
    Category(const char* name = "General");
    // Copy constructor (deep)
    Category(const Category& other);

    const char* getName() const;
    void        setName(const char* name);
    void        display() const;

    bool operator==(const Category& o) const;

    friend ostream& operator<<(ostream& out, const Category& c);
    friend istream& operator>>(istream& in,  Category& c);
};
