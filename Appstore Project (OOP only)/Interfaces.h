#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

// ---- Virtual base 1: anything that can be displayed ----
class Displayable {
public:
    virtual void display(int index) = 0;   // pure virtual
    virtual void showDetails()      = 0;   // pure virtual
    virtual ~Displayable() {}
};

// ---- Virtual base 2: anything that can be saved/loaded ----
class Saveable {
public:
    virtual void saveToFile() = 0;         // pure virtual
    virtual void loadFromFile() = 0;       // pure virtual
    virtual ~Saveable() {}
};

/*
  Diamond structure:
      Displayable    Saveable
           \         /
            \       /     <-- both inherited VIRTUALLY by BaseItem
             BaseItem
            /       \
          App       Game
            \       /
            PremiumApp     <-- multi-level + multiple inheritance demo
*/
