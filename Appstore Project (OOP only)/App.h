#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "BaseItem.h"
#include <cstring>

// Single inheritance: App -> BaseItem
class App : public BaseItem {
    char appType[30];
public:
    App();
    App(const char* n, double p, int v, const char* type,
        const char* dev, long long dlCount);
    App(const App& other);
    ~App() override;

    const char* getAppType() const;
    void        setAppType(const char* type);

    // Override pure virtuals
    void display(int index)  override;
    void saveToFile()        override;
    void loadFromFile()      override;

    // Overloaded display (static polymorphism)
    void display()              const;
    void display(int index, bool detailed);

    bool operator==(const App& o) const;

    friend ostream& operator<<(ostream& out, const App& a);
};
