#include "UserProfile.h"

int UserProfile::totalUsers = 0;

UserProfile::UserProfile() : totalPurchases(0) {
    username[0] = '\0'; email[0] = '\0';
    totalUsers++;
}

UserProfile::UserProfile(const UserProfile& other) : totalPurchases(other.totalPurchases) {
    strcpy(username, other.username);
    strcpy(email, other.email);
    totalUsers++;
}

bool UserProfile::isValidUsername(const char* name) const {
    for (int i = 0; name[i] != '\0'; i++)
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ') return false;
    return strlen(name) > 0;
}

bool UserProfile::isValidEmail(const char* mail) const {
    return strstr(mail, "@") != nullptr && strstr(mail, ".") != nullptr;
}

void UserProfile::createProfile() {
    do {
        cout << "========== CREATE PROFILE ==========\n";
        cout << "Enter your name (letters and spaces only): ";
        cin.getline(username, 50);
        if (!isValidUsername(username)) cerr << "Invalid name! Letters and spaces only.\n";
        else break;
    } while (true);

    do {
        cout << "Enter your email: ";
        cin.getline(email, 50);
        if (!isValidEmail(email)) cerr << "Invalid email format!\n";
        else break;
    } while (true);

    cout << "Profile created successfully!\n";
}

void UserProfile::showProfile(Wallet& wallet) const {
    cout << "\n========== USER PROFILE ==========\n";
    cout << "Username       : " << username << "\n";
    cout << "Email          : " << email    << "\n";
    cout << "Total Purchases: " << totalPurchases << "\n";
    cout << "Wallet Balance : Rs." << wallet.getBalance() << "\n";
    cout << "==================================\n";
    HistoryManager::showUserItems(username);
}

const char* UserProfile::getUsername()       const { return username;       }
const char* UserProfile::getEmail()          const { return email;          }
int         UserProfile::getTotalPurchases() const { return totalPurchases; }
int         UserProfile::getTotalUsers()           { return totalUsers;     }

void UserProfile::incrementPurchases() { totalPurchases++; }

bool UserProfile::operator==(const UserProfile& o) const {
    return strcmp(username, o.username) == 0;
}

ostream& operator<<(ostream& out, const UserProfile& u) {
    out << u.username << " <" << u.email << "> | Purchases: " << u.totalPurchases;
    return out;
}
istream& operator>>(istream& in, UserProfile& u) {
    cout << "Name : "; in.getline(u.username, 50);
    cout << "Email: "; in.getline(u.email, 50);
    return in;
}
