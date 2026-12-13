#include "Game.h"
#include <iostream>
#include <fstream>
#include <cstdio>

Game::Game()
    : BaseItem("Unknown", 0, 1, "Games", "Game Studio", "studio@games.com", 0, 12, "Teen")
{ strcpy(genre, "Action"); }

Game::Game(const char* n, double p, int v, const char* g, const char* dev, long long dlCount)
    : BaseItem(n, p, v, "Games", dev, "studio@games.com", dlCount, 12, "Teen")
{ strcpy(genre, g); }

Game::Game(const Game& other) : BaseItem(other) { strcpy(genre, other.genre); }

Game::~Game() {}   // BaseItem destructor handles name

const char* Game::getGenre() const       { return genre; }
void        Game::setGenre(const char* g) { strcpy(genre, g); }

// Dynamic polymorphism - overrides BaseItem pure virtual
void Game::display(int index) {
    cout << index << ". " << name;
    for (size_t i = strlen(name); i < 22; i++) cout << " ";
    if (price == 0) cout << "FREE      ";
    else { cout << "Rs." << price; for (int i = 0; i < 7; i++) cout << " "; }
    cout << "| " << version << " | " << downloads << " | "
         << reviewSystem.getAverageRating() << "/5 | [Game:" << genre << "]\n";
}

// Static polymorphism - overloaded display (no index)
void Game::display() const {
    cout << name << " (" << genre << ") - ";
    price == 0 ? cout << "FREE" : cout << "Rs." << price;
    cout << "\n";
}

// Static polymorphism - overloaded display (detailed flag)
void Game::display(int index, bool detailed) {
    display(index);
    if (detailed) showDetails();
}

void Game::saveToFile() {
    fstream f("games.txt", ios::app);
    if (!f) { cerr << "Error opening games.txt\n"; return; }
    f << "NAME:" << name << "|PRICE:" << price << "|VERSION:" << version.get()
      << "|GENRE:" << genre << "|DOWNLOADS:" << downloads.getCount()
      << "|RATING:" << reviewSystem.getAverageRating() << "\n";
    f.close();
}

void Game::loadFromFile() {
    fstream f("games.txt", ios::in);
    if (!f) return;
    char line[300], loadedName[50], g[30];
    double p, rating; int v, dl;
    while (f.getline(line, 300)) {
        if (sscanf(line, "NAME:%[^|]|PRICE:%lf|VERSION:%d|GENRE:%[^|]|DOWNLOADS:%d|RATING:%lf",
                   loadedName, &p, &v, g, &dl, &rating) == 6) {
            if (strcmp(loadedName, name) == 0) {
                setPrice(p); strcpy(genre, g); break;
            }
        }
    }
    f.close();
}

bool Game::operator==(const Game& o) const {
    return BaseItem::operator==(o) && strcmp(genre, o.genre) == 0;
}

ostream& operator<<(ostream& out, const Game& g) {
    out << static_cast<const BaseItem&>(g) << " [Game:" << g.genre << "]";
    return out;
}
