#include "BaseItem.h"
#include <cstring>
#include <cstdio>

int BaseItem::itemCount = 0;

BaseItem::BaseItem()
    : price(0), version(1), category("General"),
      developer("Unknown", "unknown@dev.com"),
      downloads(0), ageRating(3, "Everyone"), reviewSystem(10)
{
    name = new char[8];
    strcpy(name, "Unknown");
    itemCount++;
}

BaseItem::BaseItem(const char* n, double p, int v,
                   const char* cat, const char* dev, const char* email,
                   long long dlCount, int age, const char* ageDesc)
    : price(p), version(v), category(cat),
      developer(dev, email), downloads(dlCount),
      ageRating(age, ageDesc), reviewSystem(10)
{
    name = new char[strlen(n) + 1];
    strcpy(name, n);
    itemCount++;
}

// Deep copy constructor
BaseItem::BaseItem(const BaseItem& other)
    : price(other.price), version(other.version), category(other.category),
      developer(other.developer), downloads(other.downloads),
      ageRating(other.ageRating), reviewSystem(other.reviewSystem)
{
    // Deep copy of heap-allocated name
    name = new char[strlen(other.name) + 1];
    strcpy(name, other.name);
    itemCount++;
}

BaseItem::~BaseItem() {
    delete[] name;   // free heap memory; name ptr becomes dangling after this - handled by setting to nullptr implicitly
    name = nullptr;
    itemCount--;
}

const char* BaseItem::getName()    const { return name;              }
double      BaseItem::getPrice()   const { return price;             }
int         BaseItem::getVersion() const { return version.get();     }
int         BaseItem::getItemCount()     { return itemCount;         }

void BaseItem::setName(const char* n) {
    delete[] name;
    name = new char[strlen(n) + 1];
    strcpy(name, n);
}
void BaseItem::setPrice(double p) { price = p; }

void BaseItem::addDownload()                         { downloads.increment();        }
void BaseItem::addReview(const char* rev, double r)  { reviewSystem.addReview(rev, r);}

void BaseItem::showDetails() {
    cout << "\n========== ITEM DETAILS ==========\n";
    cout << "Name    : " << name << "\n";
    cout << "Price   : "; price == 0 ? cout << "FREE\n" : cout << "Rs." << price << "\n";
    cout << "Version : " << version << "\n";
    cout << "Category: " << category << "\n";
    cout << "Developer: " << developer << "\n";
    cout << "Downloads: " << downloads << "\n";
    cout << "Age Rating: " << ageRating << "\n";
    cout << "Rating  : " << reviewSystem << "\n";
    reviewSystem.displayAll();
    cout << "==================================\n";
}

bool BaseItem::operator==(const BaseItem& o) const { return strcmp(name, o.name) == 0; }
bool BaseItem::operator<=(const BaseItem& o) const { return price <= o.price; }
bool BaseItem::operator>=(const BaseItem& o) const { return price >= o.price; }

DownloadCounter BaseItem::operator+(const BaseItem& o) const {
    return downloads + o.downloads;
}

ostream& operator<<(ostream& out, const BaseItem& item) {
    out << item.name << " | Rs." << item.price << " | " << item.version;
    return out;
}
