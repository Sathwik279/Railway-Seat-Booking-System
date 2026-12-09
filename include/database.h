#pragma once

#include "sqlite3.h"

#include <string>

class SqliteDatabase {
public:
    explicit SqliteDatabase(const std::string& path);
    ~SqliteDatabase();

    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    sqlite3* handle() const;
    void execute(const std::string& sql);
    void initialize();

private:
    sqlite3* db_ = nullptr;
};
