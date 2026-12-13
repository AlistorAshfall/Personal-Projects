#include "HistoryManager.h"
#include <fstream>
#include <cstdio>
#include <cstring>

int HistoryManager::totalTransactions = 0;

void HistoryManager::log(Transaction t) {
    t.save();
    totalTransactions++;
}

int HistoryManager::getTotalTransactions() { return totalTransactions; }

void HistoryManager::show() {
    fstream f("transactions.txt", ios::in);
    if (!f) { cerr << "No transaction history found!\n"; return; }
    char line[200];
    cout << "\n========== TRANSACTION HISTORY ==========\n";
    cout << "USER            | ITEM                    | AMOUNT      | DATE\n";
    cout << "================================================================\n";
    while (f.getline(line, 200)) {
        char user[50], item[50], date[30]; double amt;
        if (sscanf(line, "USER:%[^|]|ITEM:%[^|]|AMOUNT:%lf|DATE:%s", user, item, &amt, date) == 4) {
            // HistoryManager accesses Transaction private fields via friend status
            Transaction t(user, item, amt, date);
            cout << t.username;                               // direct private access via friend
            for (int i = strlen(t.username); i < 16; i++) cout << " ";
            cout << "| " << t.item;
            for (int i = strlen(t.item); i < 24; i++) cout << " ";
            cout << "| Rs." << t.amount;
            for (int i = 0; i < 8; i++) cout << " ";
            cout << "| " << t.date << "\n";
        }
    }
    cout << "================================================================\n";
    f.close();
}

void HistoryManager::showUserItems(const char* username) {
    fstream f("transactions.txt", ios::in);
    if (!f) { cout << "No items purchased yet.\n"; return; }
    char line[200]; bool found = false; int num = 1;
    cout << "\n========== PURCHASED ITEMS ==========\n";
    while (f.getline(line, 200)) {
        char user[50], item[50], date[30]; double amt;
        if (sscanf(line, "USER:%[^|]|ITEM:%[^|]|AMOUNT:%lf|DATE:%s", user, item, &amt, date) == 4) {
            if (strcmp(user, username) == 0) {
                found = true;
                cout << num++ << ". " << item << " - Rs." << amt << " [" << date << "]\n";
            }
        }
    }
    f.close();
    if (!found) cout << "No items purchased yet.\n";
    cout << "=====================================\n";
}

// Returns heap-allocated pointer — caller must delete to avoid memory leak
// Demonstrates awareness of dynamic memory ownership
Transaction* HistoryManager::getLastTransaction(const char* username) {
    fstream f("transactions.txt", ios::in);
    if (!f) return nullptr;

    char line[200];
    Transaction* last = nullptr;    // pointer to object on heap

    while (f.getline(line, 200)) {
        char user[50], item[50], date[30]; double amt;
        if (sscanf(line, "USER:%[^|]|ITEM:%[^|]|AMOUNT:%lf|DATE:%s", user, item, &amt, date) == 4) {
            if (strcmp(user, username) == 0) {
                delete last;             // free previous to avoid memory leak
                last = new Transaction(user, item, amt, date);  // heap allocation
            }
        }
    }
    f.close();
    // Caller is responsible for delete; if forgotten = memory leak
    // If caller uses ptr after delete = dangling pointer — documented here
    return last;
}
