#include "PremiumApp.h"
#include <fstream>
#include <cstdio>

PremiumApp::PremiumApp(const char* n, double p, int appV, const char* type,
                       const char* genre, const char* dev, int dlCount, double discount)
    // With virtual inheritance, only App and Game constructors are called;
    // their shared BaseItem is constructed by the most-derived class implicitly.
    : App(n, p, appV, type, dev, dlCount),
      Game(n, p, appV, genre, dev, dlCount),
      discountRate(discount)
{
    char bundle[50];
    snprintf(bundle, 50, "%.40s Bundle", n);
    strcpy(bundleName, bundle);
}

PremiumApp::PremiumApp(const PremiumApp& other)
    : App(other), Game(other), discountRate(other.discountRate)
{
    strcpy(bundleName, other.bundleName);
}

PremiumApp::~PremiumApp() {}

double PremiumApp::getDiscountedPrice() const {
    return App::getPrice() * (1.0 - discountRate);
}

const char* PremiumApp::getBundleName() const { return bundleName; }

void PremiumApp::display(int index) {
    cout << index << ". [PREMIUM] " << App::getName();
    for (size_t i = strlen(App::getName()); i < 15; i++) cout << " ";
    cout << "Rs." << App::getPrice() << " -> Rs." << getDiscountedPrice()
         << " (" << (int)(discountRate * 100) << "% off)"
         << " | " << App::getVersion() << "\n";
}

void PremiumApp::showDetails() {
    App::showDetails();
    cout << "Bundle    : " << bundleName << "\n";
    cout << "Discounted: Rs." << getDiscountedPrice()
         << " (" << (int)(discountRate * 100) << "% off)\n";
    cout << "App Type  : " << App::getAppType() << "\n";
    cout << "Game Genre: " << Game::getGenre() << "\n";
}

void PremiumApp::saveToFile() {
    fstream f("premium.txt", ios::app);
    if (!f) { cerr << "Error opening premium.txt\n"; return; }
    f << "NAME:" << App::getName() << "|PRICE:" << App::getPrice()
      << "|DISCOUNT:" << discountRate
      << "|BUNDLE:" << bundleName << "\n";
    f.close();
}

void PremiumApp::loadFromFile() {
    fstream f("premium.txt", ios::in);
    if (!f) return;
    f.close();
}

ostream& operator<<(ostream& out, const PremiumApp& pa) {
    out << "[PREMIUM] " << pa.App::getName() << " | Rs." << pa.App::getPrice()
        << " -> Rs." << pa.getDiscountedPrice();
    return out;
}
