#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "Transaction.h"

// HistoryManager is a friend of Transaction
// All methods are static — no instances needed
class HistoryManager {
    static int totalTransactions;   // static member

public:
    static void log(Transaction t);
    static void show();
    static void showUserItems(const char* username);
    static int  getTotalTransactions();

    // Demonstrates safe dangling pointer awareness:
    // returns a heap-allocated Transaction* caller must delete
    static Transaction* getLastTransaction(const char* username);
};
