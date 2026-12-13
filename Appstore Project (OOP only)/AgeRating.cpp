#include "AgeRating.h"

AgeRating::AgeRating(int age, const char* desc) : minAge(age) { strcpy(description, desc); }

AgeRating::AgeRating(const AgeRating& other) : minAge(other.minAge) { strcpy(description, other.description); }

int         AgeRating::getMinAge()      const { return minAge;      }
const char* AgeRating::getDescription() const { return description; }

void AgeRating::setMinAge(int age)           { minAge = age;          }
void AgeRating::setDescription(const char* d){ strcpy(description, d); }

void AgeRating::display() const { cout << minAge << "+ [" << description << "]"; }

bool AgeRating::operator==(const AgeRating& o) const { return minAge == o.minAge; }
bool AgeRating::operator<=(const AgeRating& o) const { return minAge <= o.minAge; }
bool AgeRating::operator>=(const AgeRating& o) const { return minAge >= o.minAge; }

ostream& operator<<(ostream& out, const AgeRating& a) {
    out << a.minAge << "+ [" << a.description << "]";
    return out;
}
