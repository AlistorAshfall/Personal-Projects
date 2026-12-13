#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

class DownloadCounter {
    long long downloads;
    static long long globalDownloads;  // static: tracks all downloads across all items
public:
    DownloadCounter(long long initial = 0);
    DownloadCounter(const DownloadCounter& other);

    void increment();
    long long getCount() const;
    void display()  const;

    static long long getGlobalDownloads();

    // Arithmetic operators
    DownloadCounter operator+(const DownloadCounter& o) const;
    DownloadCounter operator-(const DownloadCounter& o) const;
    DownloadCounter operator%(const DownloadCounter& o) const;

    // Relational
    bool operator==(const DownloadCounter& o) const;
    bool operator<=(const DownloadCounter& o) const;
    bool operator>=(const DownloadCounter& o) const;

    // Unary
    DownloadCounter& operator++();
    DownloadCounter  operator++(int);
    DownloadCounter& operator--();

    friend ostream& operator<<(ostream& out, const DownloadCounter& d);
};
