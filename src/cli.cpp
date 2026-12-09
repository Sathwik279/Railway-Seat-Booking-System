#include "cli.h"

#include "date_utils.h"
#include "train_service.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

static void showStations(SqliteDatabase& database) {
    std::cout << "\nAvailable Stations:\n-------------------\n";
    for (const auto& station : getStations(database)) {
        std::cout << std::setw(4) << station.first << "  " << station.second << '\n';
    }
    std::cout << "-------------------\n";
}

static void bookTicket(SqliteDatabase& database, int userId) {
    showStations(database);
    int from, to;
    std::cout << "Enter SOURCE station ID: ";
    if (!(std::cin >> from)) return;
    std::cout << "Enter DESTINATION station ID: ";
    if (!(std::cin >> to)) return;
    if (from == to) {
        std::cout << "Source and destination cannot be same.\n";
        return;
    }

    std::string journeyDate;
    std::cout << "Enter journey date (YYYY-MM-DD): ";
    std::cin >> journeyDate;
    int year, month, day;
    if (!parseDate(journeyDate, year, month, day) ||
        day > daysInMonth(year, month)) {
        std::cout << "Invalid journey date.\n";
        return;
    }

    std::vector<int> valid;
    std::cout << "\nEligible trains:\n";
    for (int trainId : findCandidateTrains(database, from, to)) {
        int offset = stationOffset(database, trainId, from);
        if (offset < 0) continue;
        std::string startDate = subtractDays(journeyDate, offset);
        int weekday = isoWeekday(startDate);
        auto runningDays = getRunningDays(database, trainId);
        if (std::find(runningDays.begin(), runningDays.end(), weekday) != runningDays.end()) {
            std::cout << "Train ID: " << trainId << '\n';
            valid.push_back(trainId);
        }
    }

    if (valid.empty()) {
        std::cout << "No trains available for this route and date.\n";
        return;
    }

    int trainId;
    std::cout << "\nEnter train ID to book: ";
    if (!(std::cin >> trainId)) return;
    if (std::find(valid.begin(), valid.end(), trainId) == valid.end()) {
        std::cout << "Invalid train selection.\n";
        return;
    }

    int offset = stationOffset(database, trainId, from);
    if (offset < 0) {
        std::cout << "Invalid train route.\n";
        return;
    }
    std::string startDate = subtractDays(journeyDate, offset);
    int available = seatsAvailable(database, trainId, startDate, from, to);
    std::cout << "Available seats in this segment: " << available << '\n';
    if (available <= 0) {
        std::cout << "No seats available.\n";
        return;
    }

    std::cout << "Confirm booking? (y/n): ";
    char choice;
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        bool success = insertBooking(database, userId, trainId,
                                     journeyDate, startDate, from, to);
        std::cout << (success ? "Booking successful!\n" : "No seats available.\n");
    }
}

static void showBookings(SqliteDatabase& database, int userId) {
    auto rows = getUserBookings(database, userId);
    if (rows.empty()) {
        std::cout << "\nNo bookings found.\n";
        return;
    }

    std::cout << "\nMy Bookings:\n\n";
    std::cout << std::left << std::setw(8) << "BID"
              << std::setw(9) << "TrainID" << std::setw(20) << "Train Name"
              << std::setw(12) << "Journey" << std::setw(12) << "Start"
              << std::setw(15) << "From" << std::setw(15) << "To" << '\n';
    for (const auto& row : rows) {
        std::cout << std::left << std::setw(8) << row.bookingId
                  << std::setw(9) << row.trainId << std::setw(20) << row.trainName
                  << std::setw(12) << row.journeyDate << std::setw(12) << row.startDate
                  << std::setw(15) << row.fromStation << std::setw(15) << row.toStation << '\n';
    }
}

void runApplication(SqliteDatabase& database) {
    std::cout << "\n==== Railway Reservation System ====\n\n";
    std::cout << "Enter your USER ID to login: ";
    int userId;
    if (!(std::cin >> userId)) return;
    if (!validUser(database, userId)) {
        std::cout << "Invalid user ID.\n";
        return;
    }
    std::cout << "Login successful!\n";

    while (true) {
        std::cout << "\nMenu:\n"
                  << "1. Book Ticket\n"
                  << "2. View My Bookings\n"
                  << "3. Logout\n"
                  << "Enter choice: ";
        int choice;
        if (!(std::cin >> choice)) break;
        if (choice == 1) bookTicket(database, userId);
        else if (choice == 2) showBookings(database, userId);
        else if (choice == 3) {
            std::cout << "Logging out...\n";
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }
}
