#include "Category.h"

Category::Category(const char* name) { strcpy(categoryName, name); }

Category::Category(const Category& other) { strcpy(categoryName, other.categoryName); }

const char* Category::getName() const { return categoryName; }

void Category::setName(const char* name) { strcpy(categoryName, name); }

void Category::display() const { cout << "[" << categoryName << "]"; }

bool Category::operator==(const Category& o) const { return strcmp(categoryName, o.categoryName) == 0; }

ostream& operator<<(ostream& out, const Category& c) { out << "[" << c.categoryName << "]"; return out; }
istream& operator>>(istream& in,  Category& c)       { in.getline(c.categoryName, 30);         return in; }
