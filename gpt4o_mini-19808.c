//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DATABASE_NAME "futuristic_db.db"

// Function prototypes
int createDatabase();
int createTable();
void insertData(const char *name, const char *type, int year);
void queryData(const char *query);
void fetchAllData();
void closeDatabase();

sqlite3 *db;

// Structure to hold vehicle data
typedef struct {
    char *name;
    char *type;
    int year;
} Vehicle;

int main() {
    // Initialize the database
    if (createDatabase() != SQLITE_OK) {
        fprintf(stderr, "Could not create or open the database.\n");
        return EXIT_FAILURE;
    }

    // Create the vehicle table if it doesn't exist
    if (createTable() != SQLITE_OK) {
        fprintf(stderr, "Could not create the table.\n");
        closeDatabase();
        return EXIT_FAILURE;
    }

    // Insertion of futuristic vehicles
    insertData("Quantum Cruiser", "Spaceship", 2201);
    insertData("Sky Hopper", "Drone", 2205);
    insertData("Hoverbike", "Land Vehicle", 2210);

    // Query and display all vehicles
    printf("List of Vehicles:\n");
    fetchAllData();

    // Demonstrate querying with a specific type
    queryData("SELECT * FROM Vehicles WHERE type = 'Drone';");

    // Close the database connection
    closeDatabase();
    return EXIT_SUCCESS;
}

int createDatabase() {
    return sqlite3_open(DATABASE_NAME, &db);
}

int createTable() {
    const char *sql = "CREATE TABLE IF NOT EXISTS Vehicles ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "Name TEXT NOT NULL, "
                      "Type TEXT NOT NULL, "
                      "Year INTEGER NOT NULL);";
    char *errMsg;
    return sqlite3_exec(db, sql, 0, 0, &errMsg);
}

void insertData(const char *name, const char *type, int year) {
    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Vehicles (Name, Type, Year) VALUES ('%s', '%s', %d);", name, type, year);
    
    char *errMsg;
    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "Error inserting data: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}

void fetchAllData() {
    const char *sql = "SELECT * FROM Vehicles;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to execute query: %s\n", sqlite3_errmsg(db));
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Fetch vehicle details
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        const char *type = (const char *)sqlite3_column_text(stmt, 2);
        int year = sqlite3_column_int(stmt, 3);
        printf("Name: %s, Type: %s, Year: %d\n", name, type, year);
    }

    sqlite3_finalize(stmt);
}

void queryData(const char *query) {
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, query, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to execute query: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("Query Results:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        const char *type = (const char *)sqlite3_column_text(stmt, 2);
        int year = sqlite3_column_int(stmt, 3);
        printf("Name: %s, Type: %s, Year: %d\n", name, type, year);
    }

    sqlite3_finalize(stmt);
}

void closeDatabase() {
    sqlite3_close(db);
}