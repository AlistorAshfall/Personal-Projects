#include "Developer.h"

int Developer::totalDevelopers = 0;

Developer::Developer(const char* name, const char* mail) {
    strcpy(devName, name);
    strcpy(email, mail);
    totalDevelopers++;
}

Developer::Developer(const Developer& other) {
    strcpy(devName, other.devName);
    strcpy(email, other.email);
    totalDevelopers++;
}

Developer::~Developer() { totalDevelopers--; }

const char* Developer::getName()  const { return devName; }
const char* Developer::getEmail() const { return email;   }

void Developer::setName(const char* name) { strcpy(devName, name); }
void Developer::setEmail(const char* mail) { strcpy(email, mail); }

void Developer::display() const { cout << "Dev: " << devName << " <" << email << ">"; }

int Developer::getTotalDevelopers() { return totalDevelopers; }

bool Developer::operator==(const Developer& o) const {
    return strcmp(devName, o.devName) == 0 && strcmp(email, o.email) == 0;
}

ostream& operator<<(ostream& out, const Developer& d) {
    out << d.devName << " <" << d.email << ">";
    return out;
}
istream& operator>>(istream& in, Developer& d) {
    cout << "Developer name: "; in.getline(d.devName, 50);
    cout << "Developer email: "; in.getline(d.email, 50);
    return in;
}
