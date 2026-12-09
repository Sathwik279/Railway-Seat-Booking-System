#pragma once

#include <string>

struct BookingRow {
    long long bookingId;
    int trainId;
    std::string trainName;
    std::string journeyDate;
    std::string startDate;
    std::string fromStation;
    std::string toStation;
};
