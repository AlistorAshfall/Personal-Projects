#include "ReviewSystem.h"

ReviewSystem::ReviewSystem(int cap) : count(0), capacity(cap) {
    reviews = new char*[capacity];
    ratings = new double[capacity];
    for (int i = 0; i < capacity; i++) reviews[i] = nullptr;
}

// Deep copy constructor
ReviewSystem::ReviewSystem(const ReviewSystem& other)
    : count(other.count), capacity(other.capacity)
{
    reviews = new char*[capacity];
    ratings = new double[capacity];
    for (int i = 0; i < capacity; i++) {
        if (i < count && other.reviews[i]) {
            reviews[i] = new char[strlen(other.reviews[i]) + 1];
            strcpy(reviews[i], other.reviews[i]);
            ratings[i] = other.ratings[i];
        } else {
            reviews[i] = nullptr;
            ratings[i] = 0.0;
        }
    }
}

ReviewSystem::~ReviewSystem() {
    for (int i = 0; i < capacity; i++) {
        delete[] reviews[i];   // avoids dangling pointers
    }
    delete[] reviews;
    delete[] ratings;
}

void ReviewSystem::addReview(const char* rev, double rate) {
    if (count < capacity) {
        reviews[count] = new char[strlen(rev) + 1];
        strcpy(reviews[count], rev);
        ratings[count] = rate;
        count++;
    } else {
        cout << "Review capacity full.\n";
    }
}

double ReviewSystem::getAverageRating() const {
    if (count == 0) return 0.0;
    double sum = 0;
    for (int i = 0; i < count; i++) sum += ratings[i];
    return sum / count;
}

void ReviewSystem::displayAll() const {
    cout << "\n--- REVIEWS ---\n";
    if (count == 0) { cout << "No reviews yet.\n"; return; }
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". " << reviews[i] << " [" << ratings[i] << "/5]\n";
    }
}

int ReviewSystem::getCount() const { return count; }

ReviewSystem ReviewSystem::operator+(const ReviewSystem& o) const {
    ReviewSystem merged(capacity + o.capacity);
    for (int i = 0; i < count; i++)   merged.addReview(reviews[i],   ratings[i]);
    for (int i = 0; i < o.count; i++) merged.addReview(o.reviews[i], o.ratings[i]);
    return merged;
}

bool ReviewSystem::operator>=(const ReviewSystem& o) const { return getAverageRating() >= o.getAverageRating(); }
bool ReviewSystem::operator<=(const ReviewSystem& o) const { return getAverageRating() <= o.getAverageRating(); }
bool ReviewSystem::operator==(const ReviewSystem& o) const { return getAverageRating() == o.getAverageRating(); }

ostream& operator<<(ostream& out, const ReviewSystem& rs) {
    out << rs.getAverageRating() << "/5 (" << rs.count << " reviews)";
    return out;
}
