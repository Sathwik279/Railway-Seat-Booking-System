PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS users (
    user_id INTEGER PRIMARY KEY,
    username TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS stations (
    station_id INTEGER PRIMARY KEY,
    station_name TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS trains (
    train_id INTEGER PRIMARY KEY,
    train_name TEXT NOT NULL UNIQUE,
    total_seats INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS train_routes (
    train_id INTEGER NOT NULL,
    stop_order INTEGER NOT NULL,
    station_id INTEGER NOT NULL,
    PRIMARY KEY (train_id, stop_order),
    UNIQUE (train_id, station_id),
    FOREIGN KEY (train_id) REFERENCES trains(train_id),
    FOREIGN KEY (station_id) REFERENCES stations(station_id)
);

CREATE TABLE IF NOT EXISTS train_running_days (
    train_id INTEGER NOT NULL,
    day_of_week INTEGER NOT NULL,
    PRIMARY KEY (train_id, day_of_week),
    FOREIGN KEY (train_id) REFERENCES trains(train_id)
);

CREATE TABLE IF NOT EXISTS train_station_schedules (
    train_id INTEGER NOT NULL,
    station_id INTEGER NOT NULL,
    arrival_time TEXT,
    departure_time TEXT,
    day_offset INTEGER NOT NULL,
    PRIMARY KEY (train_id, station_id),
    FOREIGN KEY (train_id) REFERENCES trains(train_id),
    FOREIGN KEY (station_id) REFERENCES stations(station_id)
);

CREATE TABLE IF NOT EXISTS bookings (
    booking_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    train_id INTEGER,
    journey_date TEXT NOT NULL,
    train_start_date TEXT NOT NULL,
    from_station_id INTEGER,
    to_station_id INTEGER,
    booking_time TEXT DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id),
    FOREIGN KEY (train_id) REFERENCES trains(train_id),
    FOREIGN KEY (from_station_id) REFERENCES stations(station_id),
    FOREIGN KEY (to_station_id) REFERENCES stations(station_id)
);

INSERT OR IGNORE INTO users (user_id, username) VALUES (1, 'sathwik'), (2, 'santosh');

INSERT OR IGNORE INTO stations (station_id, station_name) VALUES
    (201, 'dwarapudi'), (202, 'rajahmundry'), (203, 'nidadavolu'),
    (204, 'bhimadolu'), (205, 'eluru'), (206, 'powerpet'),
    (207, 'nuzivid'), (208, 'vijayawada'), (209, 'bhimavaram');

INSERT OR IGNORE INTO trains (train_id, train_name, total_seats) VALUES
    (101, 'ratnachal', 10), (102, 'simhadri', 8), (103, 'memu', 20);

INSERT OR IGNORE INTO train_routes (train_id, stop_order, station_id) VALUES
    (101, 1, 202), (101, 2, 203), (101, 3, 205), (101, 4, 208),
    (102, 1, 201), (102, 2, 202), (102, 3, 209), (102, 4, 208),
    (103, 1, 201), (103, 2, 202), (103, 3, 203), (103, 4, 204),
    (103, 5, 205), (103, 6, 206), (103, 7, 207), (103, 8, 208);

INSERT OR IGNORE INTO train_running_days (train_id, day_of_week) VALUES
    (101, 1), (101, 3), (101, 5),
    (102, 2), (102, 4), (102, 6),
    (103, 1), (103, 2), (103, 3), (103, 4), (103, 5), (103, 6), (103, 7);

INSERT OR IGNORE INTO train_station_schedules
    (train_id, station_id, arrival_time, departure_time, day_offset) VALUES
    (101, 202, NULL, '06:00:00', 0), (101, 203, '06:45:00', '06:50:00', 0),
    (101, 205, '08:00:00', '08:05:00', 0), (101, 208, '10:00:00', NULL, 0),
    (102, 201, NULL, '22:30:00', 0), (102, 202, '23:45:00', '22:50:00', 0),
    (102, 208, '04:00:00', NULL, 1), (102, 209, '01:30:00', '01:35:00', 1),
    (103, 201, NULL, '21:00:00', 0), (103, 202, '22:30:00', '22:35:00', 0),
    (103, 203, '23:15:00', '23:20:00', 0), (103, 204, '00:10:00', '00:15:00', 1),
    (103, 205, '01:00:00', '01:05:00', 1), (103, 206, '01:30:00', '01:35:00', 1),
    (103, 207, '02:10:00', '02:15:00', 1), (103, 208, '04:30:00', NULL, 1);
