#include "date_utils.h"

#include <cstdio>
#include <stdexcept>

bool parseDate(const std::string& text, int& year, int& month, int& day) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') return false;
    try {
        year = std::stoi(text.substr(0, 4));
        month = std::stoi(text.substr(5, 2));
        day = std::stoi(text.substr(8, 2));
    } catch (...) {
        return false;
    }
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int year, int month) {
    static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return month == 2 && isLeapYear(year) ? 29 : days[month];
}

std::string subtractDays(const std::string& date, int offset) {
    int year, month, day;
    if (!parseDate(date, year, month, day)) throw std::runtime_error("invalid date");
    while (offset-- > 0) {
        --day;
        if (day == 0) {
            --month;
            if (month == 0) {
                month = 12;
                --year;
            }
            day = daysInMonth(year, month);
        }
    }
    char buffer[11];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", year, month, day);
    return buffer;
}

int isoWeekday(const std::string& date) {
    int year, month, day;
    if (!parseDate(date, year, month, day)) throw std::runtime_error("invalid date");
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3) --year;
    int weekday = (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
    return weekday == 0 ? 7 : weekday;
}
