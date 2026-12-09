#pragma once

#include <string>

bool parseDate(const std::string& text, int& year, int& month, int& day);
bool isLeapYear(int year);
int daysInMonth(int year, int month);
std::string subtractDays(const std::string& date, int offset);
int isoWeekday(const std::string& date);
