#include "Version.h"

Version::Version(int x) : v(x) {}

Version::Version(const Version& other) : v(other.v) {}

int Version::get() const { return v; }

void Version::update() { v++; }

Version& Version::operator++() { ++v; return *this; }

Version Version::operator++(int) { Version tmp(*this); v++; return tmp; }

Version& Version::operator--() { if (v > 1) --v; return *this; }

Version Version::operator--(int) { Version tmp(*this); if (v > 1) v--; return tmp; }

bool Version::operator==(const Version& o) const { return v == o.v; }
bool Version::operator<=(const Version& o) const { return v <= o.v; }
bool Version::operator>=(const Version& o) const { return v >= o.v; }

Version Version::operator+(const Version& o) const { return Version(v + o.v); }
Version Version::operator-(const Version& o) const { return Version(v > o.v ? v - o.v : 1); }

ostream& operator<<(ostream& out, const Version& v) { out << "v" << v.v; return out; }
istream& operator>>(istream& in,  Version& v)       { in >> v.v;          return in; }
