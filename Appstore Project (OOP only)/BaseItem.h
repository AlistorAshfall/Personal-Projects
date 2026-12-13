#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "Interfaces.h"
#include "Version.h"
#include "Category.h"
#include "Developer.h"
#include "DownloadCounter.h"
#include "AgeRating.h"
#include "ReviewSystem.h"

// BaseItem uses VIRTUAL inheritance from both Displayable and Saveable
// This resolves the diamond problem when App and Game are both base classes of PremiumApp
class BaseItem : public virtual Displayable, public virtual Saveable {
protected:
    char*           name;        // dynamic allocation - demonstrates deep copy
    double          price;
    Version         version;
    Category        category;
    Developer       developer;
    DownloadCounter downloads;
    AgeRating       ageRating;
    ReviewSystem    reviewSystem;

    static int itemCount;        // static: counts all BaseItem instances

public:
    // Default constructor
    BaseItem();
    // Parameterized constructor
    BaseItem(const char* n, double p, int v,
             const char* cat, const char* dev, const char* email,
             long long dlCount, int age, const char* ageDesc);
    // Copy constructor (deep copy of name*)
    BaseItem(const BaseItem& other);
    // Destructor
    virtual ~BaseItem();

    // Getters
    const char* getName()    const;
    double      getPrice()   const;
    int         getVersion() const;
    static int  getItemCount();

    // Setters
    void setName(const char* n);
    void setPrice(double p);

    void addDownload();
    void addReview(const char* rev, double rate);

    // Implemented here — shared by all subclasses
    void showDetails() override;

    // Still pure virtual — each subclass must implement
    void display(int index)  override = 0;
    void saveToFile()        override = 0;
    void loadFromFile()      override = 0;

    // Operator overloading
    bool operator==(const BaseItem& o) const;
    bool operator<=(const BaseItem& o) const;   // compare by price
    bool operator>=(const BaseItem& o) const;

    // Arithmetic: combine download counts
    DownloadCounter operator+(const BaseItem& o) const;

    friend ostream& operator<<(ostream& out, const BaseItem& item);
};
