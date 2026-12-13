#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class AgeRating {
    int  minAge;
    char description[30];
public:
    AgeRating(int age = 3, const char* desc = "Everyone");
    AgeRating(const AgeRating& other);

    int         getMinAge()     const;
    const char* getDescription()const;
    void        setMinAge(int age);
    void        setDescription(const char* desc);
    void        display()       const;

    bool operator==(const AgeRating& o) const;
    bool operator<=(const AgeRating& o) const;
    bool operator>=(const AgeRating& o) const;

    friend ostream& operator<<(ostream& out, const AgeRating& a);
};
