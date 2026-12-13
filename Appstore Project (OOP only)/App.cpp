#include "App.h"
#include <iostream>
#include <fstream>
#include <cstdio>

App::App()
    : BaseItem("Unknown", 0, 1, "Apps", "App Developer", "developer@apps.com", 0, 3, "Everyone")
{ strcpy(appType, "General"); }

App::App(const char* n, double p, int v, const char* type, const char* dev, long long dlCount)
    : BaseItem(n, p, v, "Apps", dev, "developer@apps.com", dlCount, 3, "Everyone")
{ strcpy(appType, type); }

App::App(const App& other) : BaseItem(other) { strcpy(appType, other.appType); }

App::~App() {}

const char* App::getAppType() const         { return appType;         }
void        App::setAppType(const char* t)  { strcpy(appType, t);     }

void App::display(int index) {
    cout << index << ". " << name;
    for (size_t i = strlen(name); i < 22; i++) cout << " ";
    if (price == 0) cout << "FREE      ";
    else { cout << "Rs." << price; for (int i = 0; i < 7; i++) cout << " "; }
    cout << "| " << version << " | " << downloads << " | "
         << reviewSystem.getAverageRating() << "/5 | [App:" << appType << "]\n";
}

void App::display() const {
    cout << name << " (" << appType << ") - ";
    price == 0 ? cout << "FREE" : cout << "Rs." << price;
    cout << "\n";
}

void App::display(int index, bool detailed) {
    display(index);
    if (detailed) showDetails();
}

void App::saveToFile() {
    fstream f("apps.txt", ios::app);
    if (!f) { cerr << "Error opening apps.txt\n"; return; }
    f << "NAME:" << name << "|PRICE:" << price << "|VERSION:" << version.get()
      << "|TYPE:" << appType << "|DOWNLOADS:" << downloads.getCount()
      << "|RATING:" << reviewSystem.getAverageRating() << "\n";
    f.close();
}

void App::loadFromFile() {
    fstream f("apps.txt", ios::in);
    if (!f) return;
    char line[300], loadedName[50], t[30];
    double p, rating; int v, dl;
    while (f.getline(line, 300)) {
        if (sscanf(line, "NAME:%[^|]|PRICE:%lf|VERSION:%d|TYPE:%[^|]|DOWNLOADS:%d|RATING:%lf",
                   loadedName, &p, &v, t, &dl, &rating) == 6) {
            if (strcmp(loadedName, name) == 0) {
                setPrice(p); strcpy(appType, t); break;
            }
        }
    }
    f.close();
}

bool App::operator==(const App& o) const {
    return BaseItem::operator==(o) && strcmp(appType, o.appType) == 0;
}

ostream& operator<<(ostream& out, const App& a) {
    out << static_cast<const BaseItem&>(a) << " [App:" << a.appType << "]";
    return out;
}
