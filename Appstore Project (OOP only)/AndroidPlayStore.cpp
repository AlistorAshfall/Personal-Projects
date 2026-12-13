#include "AndroidPlayStore.h"

// ---- Init helpers ----
void AndroidPlayStore::initFreeApps() {
    freeApps[freeAppCount++] = new App("WhatsApp",   0, 1, "Social",       "Meta",         500000000);
    freeApps[freeAppCount++] = new App("Instagram",  0, 1, "Social",       "Meta",         200000000);
    freeApps[freeAppCount++] = new App("Twitter",    0, 1, "Social",       "X Corp",       100000000);
    freeApps[freeAppCount++] = new App("Gmail",      0, 1, "Productivity", "Google",      1000000000);
    freeApps[freeAppCount++] = new App("YouTube",    0, 1, "Video",        "Google",      5000000000);
    freeApps[freeAppCount++] = new App("Snapchat",   0, 1, "Social",       "Snap Inc",     50000000);
    freeApps[freeAppCount++] = new App("TikTok",     0, 1, "Video",        "ByteDance",   300000000);
    freeApps[freeAppCount++] = new App("Zoom",       0, 1, "Productivity", "Zoom Video",    500000);
    freeApps[freeAppCount++] = new App("Messenger",  0, 1, "Social",       "Meta",        100000000);
    freeApps[freeAppCount++] = new App("Telegram",   0, 1, "Social",       "Telegram",     70000000);
}

void AndroidPlayStore::initFreeGames() {
    freeGames[freeGameCount++] = new Game("PUBG Mobile",    0, 1, "Battle Royale", "Tencent",   100000000);
    freeGames[freeGameCount++] = new Game("Among Us",       0, 1, "Multiplayer",   "InnerSloth",  5000000);
    freeGames[freeGameCount++] = new Game("Candy Crush",    0, 1, "Puzzle",        "King",       50000000);
    freeGames[freeGameCount++] = new Game("Subway Surfers", 0, 1, "Runner",        "Kiloo",     100000000);
    freeGames[freeGameCount++] = new Game("Clash Royale",   0, 1, "Strategy",      "Supercell",  10000000);
    freeGames[freeGameCount++] = new Game("Brawl Stars",    0, 1, "Action",        "Supercell",   5000000);
    freeGames[freeGameCount++] = new Game("Minecraft",      0, 1, "Sandbox",       "Mojang",     20000000);
    freeGames[freeGameCount++] = new Game("Asphalt 9",      0, 1, "Racing",        "Gameloft",    5000000);
    freeGames[freeGameCount++] = new Game("Genshin Impact", 0, 1, "RPG",           "miHoYo",     10000000);
    freeGames[freeGameCount++] = new Game("Fortnite",       0, 1, "Battle Royale", "Epic Games",  35000000);
}

void AndroidPlayStore::initPaidApps() {
    paidApps[paidAppCount++] = new App("Netflix",         300, 2, "Streaming",   "Netflix Inc", 50000000);
    paidApps[paidAppCount++] = new App("Spotify",         200, 1, "Music",       "Spotify AB", 100000000);
    paidApps[paidAppCount++] = new App("HBO Max",         250, 1, "Streaming",   "WarnerMedia", 10000000);
    paidApps[paidAppCount++] = new App("Amazon Prime",    350, 1, "Streaming",   "Amazon",      20000000);
    paidApps[paidAppCount++] = new App("Disney Plus",     400, 1, "Streaming",   "Disney",      30000000);
    paidApps[paidAppCount++] = new App("YouTube Premium", 500, 1, "Video",       "Google",       5000000);
    paidApps[paidAppCount++] = new App("Hulu",            300, 1, "Streaming",   "Disney",       4000000);
    paidApps[paidAppCount++] = new App("Crunchyroll",     250, 1, "Anime",       "Sony",         5000000);
    paidApps[paidAppCount++] = new App("Audible",         450, 1, "Audiobooks",  "Amazon",       1000000);
    paidApps[paidAppCount++] = new App("Skillshare",      600, 1, "Education",   "Skillshare",    500000);
}

void AndroidPlayStore::initPaidGames() {
    paidGames[paidGameCount++] = new Game("GTA 6",           1200, 1, "Action",      "Rockstar",   500000);
    paidGames[paidGameCount++] = new Game("Cyberpunk 2077",  1500, 1, "RPG",         "CD Projekt", 300000);
    paidGames[paidGameCount++] = new Game("FIFA 22",         1000, 1, "Sports",      "EA Sports", 1000000);
    paidGames[paidGameCount++] = new Game("Call of Duty",    1300, 1, "FPS",         "Activision",2000000);
    paidGames[paidGameCount++] = new Game("Assassins Creed", 1400, 1, "Action",      "Ubisoft",    800000);
    paidGames[paidGameCount++] = new Game("Resident Evil",   1200, 1, "Horror",      "Capcom",     600000);
    paidGames[paidGameCount++] = new Game("Far Cry 6",       1100, 1, "FPS",         "Ubisoft",    700000);
    paidGames[paidGameCount++] = new Game("Battlefield 2042",1250, 1, "FPS",         "EA DICE",    500000);
    paidGames[paidGameCount++] = new Game("Valorant",        1350, 1, "FPS",         "Riot Games",1500000);
    paidGames[paidGameCount++] = new Game("League of Legends",1500,1, "MOBA",        "Riot Games",5000000);
}

void AndroidPlayStore::initPremium() {
    // PremiumApp: multi-level + multiple inheritance; diamond resolved via virtual base
    premiumItems[premiumCount++] = new PremiumApp("Netflix+Games", 1800, 2, "Streaming", "Action",   "Mega Corp", 1000000, 0.15);
    premiumItems[premiumCount++] = new PremiumApp("Spotify+Games", 1500, 1, "Music",     "Puzzle",   "Audio Corp", 500000, 0.10);
    premiumItems[premiumCount++] = new PremiumApp("Disney Bundle",  2000, 1, "Streaming", "Adventure","Disney",    800000, 0.20);
    premiumItems[premiumCount++] = new PremiumApp("Game Pass",      2500, 1, "Gaming",    "Various",  "Microsoft", 600000, 0.25);
    premiumItems[premiumCount++] = new PremiumApp("Amazon Bundle",  1700, 1, "Streaming", "RPG",      "Amazon",    400000, 0.12);
}

// ---- Constructor ----
AndroidPlayStore::AndroidPlayStore() : wallet(""), user() {
    user.createProfile();
    wallet = Wallet(user.getUsername());
    freeAppCount = freeGameCount = paidAppCount = paidGameCount = premiumCount = 0;
    initFreeApps(); initFreeGames(); initPaidApps(); initPaidGames(); initPremium();
}

// ---- Destructor ----
AndroidPlayStore::~AndroidPlayStore() {
    for (int i = 0; i < freeAppCount;  i++) { delete freeApps[i];    freeApps[i]  = nullptr; }
    for (int i = 0; i < freeGameCount; i++) { delete freeGames[i];   freeGames[i] = nullptr; }
    for (int i = 0; i < paidAppCount;  i++) { delete paidApps[i];    paidApps[i]  = nullptr; }
    for (int i = 0; i < paidGameCount; i++) { delete paidGames[i];   paidGames[i] = nullptr; }
    for (int i = 0; i < premiumCount;  i++) { delete premiumItems[i]; premiumItems[i] = nullptr; }
    // After delete, pointers set to nullptr -> prevents dangling pointer use
}

// ---- Buy items ----
void AndroidPlayStore::buyItems(BaseItem* apps[], int appCount, BaseItem* games[], int gameCount, bool isPaid) {
    int total = appCount + gameCount;
    if (total == 0) { cout << "No items available.\n"; return; }

    cout << (isPaid ? "\n--- PAID ITEMS ---\n" : "\n--- FREE ITEMS ---\n");
    int idx = 1;
    for (int i = 0; i < appCount;  i++) apps[i]->display(idx++);
    for (int i = 0; i < gameCount; i++) games[i]->display(idx++);

    cout << "Enter item number to Buy/Download (0 to return): ";
    int choice;
    if (!(cin >> choice)) { cerr << "Invalid input!\n"; cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000, '\n');
    if (choice <= 0 || choice > total) return;

    BaseItem* selected = (choice <= appCount) ? apps[choice-1] : games[choice-appCount-1];
    if (!selected) return;

    double price = selected->getPrice();
    if (price > 0) {
        if (wallet.pay(price)) {
            cout << "Purchase successful. Rs." << price << " deducted.\n";
            cout << "Wallet: " << wallet << "\n";   // uses operator<<
            Transaction t(user.getUsername(), selected->getName(), price);
            HistoryManager::log(t);
            user.incrementPurchases();
            selected->saveToFile();
        } else {
            cout << "Insufficient balance. Please add funds.\n";
        }
    } else {
        selected->addDownload();
        cout << "Download started for " << *selected << "\n";  // uses operator<<
        Transaction t(user.getUsername(), selected->getName(), 0);
        HistoryManager::log(t);
        user.incrementPurchases();
    }
}

// ---- Browse premium (PremiumApp array) ----
void AndroidPlayStore::browsePremium() {
    if (premiumCount == 0) { cout << "No premium items.\n"; return; }
    cout << "\n--- PREMIUM BUNDLES ---\n";
    for (int i = 0; i < premiumCount; i++) {
        premiumItems[i]->display(i + 1);
    }
    cout << "Enter item number to Buy (0 to return): ";
    int choice;
    if (!(cin >> choice)) { cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');
    if (choice <= 0 || choice > premiumCount) return;

    PremiumApp* sel = premiumItems[choice - 1];
    double discounted = sel->getDiscountedPrice();

    if (wallet.pay(discounted)) {
        cout << "Premium bundle purchased! Rs." << discounted << " deducted.\n";
        cout << *sel << "\n";    // uses operator<<
        Transaction t(user.getUsername(), sel->App::getName(), discounted);
        HistoryManager::log(t);
        user.incrementPurchases();
        sel->saveToFile();
    } else {
        cout << "Insufficient balance.\n";
    }
}

// ---- View details ----
void AndroidPlayStore::viewItemDetails() {
    cout << "\n1. Free Items\n2. Paid Items\n3. Premium Items\nChoose list: ";
    int listChoice;
    if (!(cin >> listChoice)) { cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');

    if (listChoice == 1) {
        if (freeAppCount + freeGameCount == 0) { cout << "No free items.\n"; return; }
        int idx = 1;
        for (int i = 0; i < freeAppCount;  i++) freeApps[i]->display(idx++);
        for (int i = 0; i < freeGameCount; i++) freeGames[i]->display(idx++);
        cout << "Enter item number (0 to return): ";
        int c; if (!(cin >> c)) { cin.clear(); cin.ignore(10000,'\n'); return; }
        cin.ignore(10000,'\n');
        if (c <= 0 || c > freeAppCount + freeGameCount) return;
        BaseItem* sel = (c <= freeAppCount) ? freeApps[c-1] : freeGames[c-freeAppCount-1];
        if (sel) sel->showDetails();
    } else if (listChoice == 2) {
        if (paidAppCount + paidGameCount == 0) { cout << "No paid items.\n"; return; }
        int idx = 1;
        for (int i = 0; i < paidAppCount;  i++) paidApps[i]->display(idx++);
        for (int i = 0; i < paidGameCount; i++) paidGames[i]->display(idx++);
        cout << "Enter item number (0 to return): ";
        int c; if (!(cin >> c)) { cin.clear(); cin.ignore(10000,'\n'); return; }
        cin.ignore(10000,'\n');
        if (c <= 0 || c > paidAppCount + paidGameCount) return;
        BaseItem* sel = (c <= paidAppCount) ? paidApps[c-1] : paidGames[c-paidAppCount-1];
        if (sel) sel->showDetails();
    } else if (listChoice == 3) {
        for (int i = 0; i < premiumCount; i++) premiumItems[i]->showDetails();
    } else {
        cout << "Invalid choice.\n";
    }
}

// ---- Add review ----
void AndroidPlayStore::addReviewToItem() {
    cout << "\n1. Free Items\n2. Paid Items\nChoose list to review: ";
    int listChoice;
    if (!(cin >> listChoice)) { cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');

    BaseItem** list1 = nullptr; int count1 = 0;
    BaseItem** list2 = nullptr; int count2 = 0;

    if (listChoice == 1) { list1 = freeApps; count1 = freeAppCount; list2 = freeGames; count2 = freeGameCount; }
    else if (listChoice == 2) { list1 = paidApps; count1 = paidAppCount; list2 = paidGames; count2 = paidGameCount; }
    else { cout << "Invalid choice.\n"; return; }

    int idx = 1;
    for (int i = 0; i < count1; i++) list1[i]->display(idx++);
    for (int i = 0; i < count2; i++) list2[i]->display(idx++);

    cout << "Enter item number to review (0 to return): ";
    int choice;
    if (!(cin >> choice)) { cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');
    if (choice <= 0 || choice > count1 + count2) return;

    BaseItem* selected = (choice <= count1) ? list1[choice-1] : list2[choice-count1-1];
    if (!selected) return;

    char rev[100]; double rate;
    cout << "Enter review text: "; cin.getline(rev, 100);
    cout << "Enter rating (0.0 - 5.0): ";
    if (!(cin >> rate)) { cerr << "Invalid rating!\n"; cin.clear(); cin.ignore(10000,'\n'); return; }
    cin.ignore(10000,'\n');
    selected->addReview(rev, rate);
    cout << "Review added successfully.\n";
}

// ---- Stats ----
void AndroidPlayStore::showStats() const {
    cout << "\n========== STORE STATISTICS ==========\n";
    cout << "Total items created  : " << BaseItem::getItemCount()                << "\n";
    cout << "Total global downloads: " << DownloadCounter::getGlobalDownloads()  << "\n";
    cout << "Total transactions   : " << HistoryManager::getTotalTransactions()  << "\n";
    cout << "Total users created  : " << UserProfile::getTotalUsers()            << "\n";
    cout << "=======================================\n";
}

// ---- Main menu ----
void AndroidPlayStore::open() {
    int ch;
    do {
        cout << "\n============================================\n";
        cout << "      ANDROID PLAY STORE - PREMIUM       \n";
        cout << "============================================\n";
        cout << "1.  Browse Free Items\n";
        cout << "2.  Browse Paid Items\n";
        cout << "3.  Browse Premium Bundles\n";
        cout << "4.  View Item Details\n";
        cout << "5.  Add Review to Item\n";
        cout << "6.  View Wallet\n";
        cout << "7.  Add Balance\n";
        cout << "8.  My Profile\n";
        cout << "9.  Transaction History\n";
        cout << "10. Store Statistics\n";
        cout << "0.  Exit Store\n";
        cout << "============================================\n";
        cout << "Enter Choice: ";

        if (!(cin >> ch)) { cerr << "Invalid input!\n"; cin.clear(); cin.ignore(10000,'\n'); continue; }
        cin.ignore(10000, '\n');

        switch (ch) {
            case 1:  buyItems(freeApps, freeAppCount, freeGames, freeGameCount, false); break;
            case 2:  buyItems(paidApps, paidAppCount, paidGames, paidGameCount, true);  break;
            case 3:  browsePremium();       break;
            case 4:  viewItemDetails();     break;
            case 5:  addReviewToItem();     break;
            case 6:  wallet.show();         break;
            case 7:  wallet.addBalanceAdvanced(); break;
            case 8:  user.showProfile(const_cast<Wallet&>(wallet)); break;
            case 9:  HistoryManager::show(); break;
            case 10: showStats();           break;
            case 0:  cout << "Exiting Play Store. Goodbye!\n"; break;
            default: cerr << "Invalid choice!\n";
        }
    } while (ch != 0);
}
