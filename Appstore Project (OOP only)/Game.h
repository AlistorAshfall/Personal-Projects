#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "BaseItem.h"
#include <cstring>

// Single inheritance: Game -> BaseItem
class Game : public BaseItem {
    char genre[30];
public:
    // Default constructor
    Game();
    // Parameterized constructor
    Game(const char* n, double p, int v, const char* g,
         const char* dev, long long dlCount);
    // Copy constructor
    Game(const Game& other);
    ~Game() override;

    const char* getGenre() const;
    void        setGenre(const char* g);

    // Override pure virtuals (dynamic polymorphism)
    void display(int index)  override;
    void saveToFile()        override;
    void loadFromFile()      override;

    // Function overloading (static polymorphism)
    void display() const;                    // overload: display with no index
    void display(int index, bool detailed);  // overload: detailed flag

    // Operator overloading
    bool operator==(const Game& o) const;

    friend ostream& operator<<(ostream& out, const Game& g);
};
