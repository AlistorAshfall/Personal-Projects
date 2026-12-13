#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "App.h"
#include "Game.h"
#include "PremiumApp.h"
#include "Wallet.h"
#include "UserProfile.h"
#include "HistoryManager.h"

class AndroidPlayStore {
    // Arrays of pointers to objects (polymorphic)
    BaseItem* freeApps[10];
    BaseItem* freeGames[10];
    BaseItem* paidApps[10];
    BaseItem* paidGames[10];
    PremiumApp* premiumItems[5];   // array of PremiumApp pointers

    int freeAppCount, freeGameCount, paidAppCount, paidGameCount, premiumCount;

    Wallet      wallet;
    UserProfile user;

    // Private helpers
    void buyItems(BaseItem* apps[], int appCount, BaseItem* games[], int gameCount, bool isPaid);
    void browsePremium();
    void viewItemDetails();
    void addReviewToItem();
    void showStats() const;
    void initFreeApps();
    void initFreeGames();
    void initPaidApps();
    void initPaidGames();
    void initPremium();

public:
    AndroidPlayStore();
    AndroidPlayStore(const AndroidPlayStore&) = delete;   // no copy of the store
    ~AndroidPlayStore();

    void open();
};
