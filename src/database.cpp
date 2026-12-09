#include "database.h"

#include <fstream>
#include <iterator>
#include <stdexcept>

SqliteDatabase::SqliteDatabase(const std::string& path) {
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        std::string message = db_ ? sqlite3_errmsg(db_) : "unable to open database";
        if (db_) sqlite3_close(db_);
        db_ = nullptr;
        throw std::runtime_error(message);
    }
    sqlite3_busy_timeout(db_, 5000);
    execute("PRAGMA foreign_keys = ON;");
}

SqliteDatabase::~SqliteDatabase() {
    if (db_) sqlite3_close(db_);
}

sqlite3* SqliteDatabase::handle() const {
    return db_;
}

void SqliteDatabase::execute(const std::string& sql) {
    char* error = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &error) != SQLITE_OK) {
        std::string message = error ? error : "SQLite error";
        sqlite3_free(error);
        throw std::runtime_error(message);
    }
}

void SqliteDatabase::initialize() {
    std::ifstream schema("schema.sql");
    if (!schema) throw std::runtime_error("schema.sql was not found");
    std::string sql((std::istreambuf_iterator<char>(schema)),
                    std::istreambuf_iterator<char>());
    execute(sql);
}
