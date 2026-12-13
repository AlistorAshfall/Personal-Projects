#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "App.h"
#include "Game.h"

/*
 * PremiumApp demonstrates:
 *  - Multi-level inheritance:   BaseItem -> App -> PremiumApp
 *  - Multiple inheritance:      PremiumApp inherits from BOTH App and Game
 *  - Diamond problem resolution: Both App and Game share BaseItem via virtual inheritance,
 *    so there is exactly ONE copy of BaseItem inside PremiumApp (no ambiguity).
 *
 *  Hierarchy:
 *      Displayable   Saveable
 *           \       /   (virtual)
 *           BaseItem
 *           /      \
 *         App      Game
 *           \      /
 *           PremiumApp
 */
class PremiumApp : public App, public Game {
    char  bundleName[50];
    const double discountRate;   // const data member
public:
    PremiumApp(const char* n, double p, int appV, const char* type,
               const char* genre, const char* dev, int dlCount,
               double discount = 0.10);
    PremiumApp(const PremiumApp& other);
    ~PremiumApp() override;

    double getDiscountedPrice() const;
    const char* getBundleName() const;

    // Must override again to resolve ambiguity between App and Game
    void display(int index)  override;
    void saveToFile()        override;
    void loadFromFile()      override;
    void showDetails()       override;

    friend ostream& operator<<(ostream& out, const PremiumApp& pa);
};
