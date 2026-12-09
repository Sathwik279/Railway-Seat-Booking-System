# Railway Seat Booking System

A C++ railway ticket booking system backed by SQLite.

## Features

- 🚂 Search and find trains between stations
- 🎫 Book train tickets with real-time seat availability
- 👤 View your booking history
- 📅 Check trains by date and availability
- 🗺️ Support for multi-stop train routes

## Project Structure

```
.
├── main.cpp             # Application entry point
├── include/             # Public module headers
├── src/                 # Database, service, date, and CLI implementations
├── sqlite3.c            # SQLite amalgamation
├── sqlite3.h
├── schema.sql           # SQLite schema and seed data
├── CMakeLists.txt       # Build configuration
└── README.md
```

## Prerequisites

- C++17 compiler
- CMake 3.16+

## Installation

1. **Install dependencies:**

```bash
No package installation is required. The SQLite amalgamation is included.
```

2. **Setup database:**

```bash
The database is initialized automatically when the application starts. To reset it, delete `railway.db` and run the application again.
```

3. **Update credentials in `db.py`:**

```python
The application uses `railway.db` in the current working directory.
```

## Usage

Run the application:

```bash
cmake -S . -B build
cmake --build build
./build/railway
```

### Steps to Book a Ticket:

1. Enter your User ID
2. Choose source and destination stations
3. Select journey date (YYYY-MM-DD format)
4. Pick a train from available options
5. Confirm booking

### View Your Bookings:

Enter your User ID to see all your past bookings with details like train name, date, and stations.

## Database Tables

- `stations` - Railway stations
- `trains` - Train information
- `train_routes` - Train stops and order
- `train_station_schedules` - Station timing
- `train_running_days` - Operating days
- `bookings` - User reservations

## Troubleshooting

**MySQL connection error?**

- Check credentials in `db.py`
- Ensure MySQL is running
- Verify database exists

**No trains found?**

- Confirm stations are in the system
- Check if train operates on that day
- Use correct date format

**No seats available?**

- Check train capacity
- Verify existing bookings
- Try different dates/trains

## Main Functions

- `book_ticket(user_id)` - Book a new ticket
- `show_my_bookings(user_id)` - View your bookings
- `show_stations()` - List all stations
- `find_candidate_trains(src, dst)` - Search trains
- `seats_available(train_id, date, src, dst)` - Check availability

## Future Improvements

- User authentication
- Ticket cancellation
- Payment integration
- Web interface
- Email confirmations

---

Built with Python and MySQL | v1.0 | February 2026
