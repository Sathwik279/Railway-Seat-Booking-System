#include "train_service.h"

#include <stdexcept>

static void prepare(sqlite3* db, sqlite3_stmt*& statement,
                    const char* sql) {
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}

bool validUser(SqliteDatabase& database, int userId) {
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement, "SELECT 1 FROM users WHERE user_id=?");
    sqlite3_bind_int(statement, 1, userId);
    bool valid = sqlite3_step(statement) == SQLITE_ROW;
    sqlite3_finalize(statement);
    return valid;
}

std::vector<std::pair<int, std::string>> getStations(SqliteDatabase& database) {
    std::vector<std::pair<int, std::string>> result;
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement,
            "SELECT station_id, station_name FROM stations ORDER BY station_id");
    while (sqlite3_step(statement) == SQLITE_ROW) {
        result.emplace_back(
            sqlite3_column_int(statement, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 1)));
    }
    sqlite3_finalize(statement);
    return result;
}

std::vector<int> findCandidateTrains(SqliteDatabase& database, int from, int to) {
    std::vector<int> result;
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement, R"SQL(
        SELECT r1.train_id
        FROM train_routes r1
        JOIN train_routes r2 ON r1.train_id = r2.train_id
        WHERE r1.station_id=? AND r2.station_id=? AND r1.stop_order < r2.stop_order
    )SQL");
    sqlite3_bind_int(statement, 1, from);
    sqlite3_bind_int(statement, 2, to);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        result.push_back(sqlite3_column_int(statement, 0));
    }
    sqlite3_finalize(statement);
    return result;
}

int stationOffset(SqliteDatabase& database, int trainId, int stationId) {
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement,
            "SELECT day_offset FROM train_station_schedules WHERE train_id=? AND station_id=?");
    sqlite3_bind_int(statement, 1, trainId);
    sqlite3_bind_int(statement, 2, stationId);
    int offset = -1;
    if (sqlite3_step(statement) == SQLITE_ROW) {
        offset = sqlite3_column_int(statement, 0);
    }
    sqlite3_finalize(statement);
    return offset;
}

std::vector<int> getRunningDays(SqliteDatabase& database, int trainId) {
    std::vector<int> result;
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement,
            "SELECT day_of_week FROM train_running_days WHERE train_id=?");
    sqlite3_bind_int(statement, 1, trainId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        result.push_back(sqlite3_column_int(statement, 0));
    }
    sqlite3_finalize(statement);
    return result;
}

std::map<int, int> getRoute(SqliteDatabase& database, int trainId) {
    std::map<int, int> result;
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement,
            "SELECT station_id, stop_order FROM train_routes WHERE train_id=?");
    sqlite3_bind_int(statement, 1, trainId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        result[sqlite3_column_int(statement, 0)] = sqlite3_column_int(statement, 1);
    }
    sqlite3_finalize(statement);
    return result;
}

int getTotalSeats(SqliteDatabase& database, int trainId) {
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement,
            "SELECT total_seats FROM trains WHERE train_id=?");
    sqlite3_bind_int(statement, 1, trainId);
    int result = sqlite3_step(statement) == SQLITE_ROW
                     ? sqlite3_column_int(statement, 0)
                     : 0;
    sqlite3_finalize(statement);
    return result;
}

int seatsAvailable(SqliteDatabase& database, int trainId,
                   const std::string& trainStartDate, int from, int to) {
    auto route = getRoute(database, trainId);
    int newFrom = route[from];
    int newTo = route[to];
    int overlap = 0;

    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement, R"SQL(
        SELECT from_station_id, to_station_id
        FROM bookings
        WHERE train_id=? AND train_start_date=?
    )SQL");
    sqlite3_bind_int(statement, 1, trainId);
    sqlite3_bind_text(statement, 2, trainStartDate.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        int bookedFrom = route[sqlite3_column_int(statement, 0)];
        int bookedTo = route[sqlite3_column_int(statement, 1)];
        if (bookedFrom < newTo && bookedTo > newFrom) ++overlap;
    }
    sqlite3_finalize(statement);
    return getTotalSeats(database, trainId) - overlap;
}

bool insertBooking(SqliteDatabase& database, int userId, int trainId,
                   const std::string& journeyDate,
                   const std::string& trainStartDate,
                   int from, int to) {
    database.execute("BEGIN IMMEDIATE;");
    try {
        if (seatsAvailable(database, trainId, trainStartDate, from, to) <= 0) {
            database.execute("ROLLBACK;");
            return false;
        }

        sqlite3_stmt* statement = nullptr;
        prepare(database.handle(), statement, R"SQL(
            INSERT INTO bookings
            (user_id, train_id, journey_date, train_start_date, from_station_id, to_station_id)
            VALUES (?, ?, ?, ?, ?, ?)
        )SQL");
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_int(statement, 2, trainId);
        sqlite3_bind_text(statement, 3, journeyDate.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(statement, 4, trainStartDate.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 5, from);
        sqlite3_bind_int(statement, 6, to);
        int result = sqlite3_step(statement);
        sqlite3_finalize(statement);
        if (result != SQLITE_DONE) {
            throw std::runtime_error(sqlite3_errmsg(database.handle()));
        }
        database.execute("COMMIT;");
        return true;
    } catch (...) {
        database.execute("ROLLBACK;");
        throw;
    }
}

std::vector<BookingRow> getUserBookings(SqliteDatabase& database, int userId) {
    std::vector<BookingRow> rows;
    sqlite3_stmt* statement = nullptr;
    prepare(database.handle(), statement, R"SQL(
        SELECT b.booking_id, b.train_id, t.train_name, b.journey_date,
               b.train_start_date, s1.station_name, s2.station_name
        FROM bookings b
        JOIN trains t ON b.train_id = t.train_id
        JOIN stations s1 ON b.from_station_id = s1.station_id
        JOIN stations s2 ON b.to_station_id = s2.station_id
        WHERE b.user_id=?
        ORDER BY b.booking_time DESC
    )SQL");
    sqlite3_bind_int(statement, 1, userId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        rows.push_back({
            sqlite3_column_int64(statement, 0),
            sqlite3_column_int(statement, 1),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 6))
        });
    }
    sqlite3_finalize(statement);
    return rows;
}
