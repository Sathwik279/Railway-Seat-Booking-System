#pragma once

#include "database.h"
#include "models.h"

#include <map>
#include <string>
#include <utility>
#include <vector>

bool validUser(SqliteDatabase& database, int userId);
std::vector<std::pair<int, std::string>> getStations(SqliteDatabase& database);
std::vector<int> findCandidateTrains(SqliteDatabase& database, int from, int to);
int stationOffset(SqliteDatabase& database, int trainId, int stationId);
std::vector<int> getRunningDays(SqliteDatabase& database, int trainId);
std::map<int, int> getRoute(SqliteDatabase& database, int trainId);
int getTotalSeats(SqliteDatabase& database, int trainId);
int seatsAvailable(SqliteDatabase& database, int trainId,
                   const std::string& trainStartDate, int from, int to);
bool insertBooking(SqliteDatabase& database, int userId, int trainId,
                   const std::string& journeyDate,
                   const std::string& trainStartDate,
                   int from, int to);
std::vector<BookingRow> getUserBookings(SqliteDatabase& database, int userId);
