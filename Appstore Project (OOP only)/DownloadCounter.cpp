#include "DownloadCounter.h"

long long DownloadCounter::globalDownloads = 0;

DownloadCounter::DownloadCounter(long long initial) : downloads(initial) { globalDownloads += initial; }

DownloadCounter::DownloadCounter(const DownloadCounter& other) : downloads(other.downloads) {}

void DownloadCounter::increment() { downloads++; globalDownloads++; }

long long DownloadCounter::getCount() const { return downloads; }

long long DownloadCounter::getGlobalDownloads() { return globalDownloads; }

void DownloadCounter::display() const {
    if      (downloads >= 1000000) cout << (downloads / 1000000) << "M+";
    else if (downloads >= 1000)    cout << (downloads / 1000)    << "K+";
    else                           cout << downloads;
}

DownloadCounter DownloadCounter::operator+(const DownloadCounter& o) const { return DownloadCounter(downloads + o.downloads); }
DownloadCounter DownloadCounter::operator-(const DownloadCounter& o) const { return DownloadCounter(downloads > o.downloads ? downloads - o.downloads : 0); }
DownloadCounter DownloadCounter::operator%(const DownloadCounter& o) const { return (o.downloads != 0) ? DownloadCounter(downloads % o.downloads) : DownloadCounter(0); }

bool DownloadCounter::operator==(const DownloadCounter& o) const { return downloads == o.downloads; }
bool DownloadCounter::operator<=(const DownloadCounter& o) const { return downloads <= o.downloads; }
bool DownloadCounter::operator>=(const DownloadCounter& o) const { return downloads >= o.downloads; }

DownloadCounter& DownloadCounter::operator++()    { ++downloads; globalDownloads++; return *this; }
DownloadCounter  DownloadCounter::operator++(int) { DownloadCounter tmp(*this); downloads++; globalDownloads++; return tmp; }
DownloadCounter& DownloadCounter::operator--()    { if (downloads > 0) { --downloads; } return *this; }

ostream& operator<<(ostream& out, const DownloadCounter& d) {
    if      (d.downloads >= 1000000) out << (d.downloads / 1000000) << "M+";
    else if (d.downloads >= 1000)    out << (d.downloads / 1000)    << "K+";
    else                             out << d.downloads;
    return out;
}
