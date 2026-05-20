#pragma once
#include <string>
#include <sstream>
#include <iomanip>

struct CDate {
    unsigned short int year, month, day;

    CDate() : year(0), month(0), day(0) {}
    CDate(unsigned short y, unsigned short m, unsigned short d) : year(y), month(m), day(d) {}

    bool operator<(const CDate& o) const {
        if (year != o.year) return year < o.year;
        if (month != o.month) return month < o.month;
        return day < o.day;
    }
    bool operator>(const CDate& o)  const { return o < *this; }
    bool operator<=(const CDate& o) const { return !(o < *this); }
    bool operator>=(const CDate& o) const { return !(*this < o); }
    bool operator==(const CDate& o) const {
        return year == o.year && month == o.month && day == o.day;
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << day << "."
            << std::setw(2) << std::setfill('0') << month << "."
            << year;
        return oss.str();
    }
};
