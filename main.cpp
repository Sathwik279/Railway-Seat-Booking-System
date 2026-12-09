#include "cli.h"
#include "database.h"

#include <exception>
#include <iostream>

int main() {
    try {
        SqliteDatabase database("railway.db");
        database.initialize();
        runApplication(database);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
