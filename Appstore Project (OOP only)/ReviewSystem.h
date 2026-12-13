#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class ReviewSystem {
    char**  reviews;     // dynamic array (heap) - demonstrates deep copy
    double* ratings;
    int     count;
    int     capacity;
public:
    ReviewSystem(int cap = 10);
    ReviewSystem(const ReviewSystem& other);   // deep copy constructor
    ~ReviewSystem();                           // destructor - avoids memory leak

    void   addReview(const char* rev, double rate);
    double getAverageRating() const;
    void   displayAll()       const;
    int    getCount()         const;

    // Arithmetic: merge two review systems
    ReviewSystem operator+(const ReviewSystem& o) const;

    // Relational: compare by average rating
    bool operator>=(const ReviewSystem& o) const;
    bool operator<=(const ReviewSystem& o) const;
    bool operator==(const ReviewSystem& o) const;

    friend ostream& operator<<(ostream& out, const ReviewSystem& rs);
};
