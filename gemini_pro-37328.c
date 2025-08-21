//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Define the database file name
#define DB_FILE "chinook.db"

// Define the SQL query
#define SQL_QUERY "SELECT * FROM artists WHERE Name LIKE ?1;"

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the search term to the SQL statement
    const char *searchTerm = "%Aerosmith%";
    rc = sqlite3_bind_text(stmt, 1, searchTerm, -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding search term: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the SQL statement
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Get the column values
        int artistId = sqlite3_column_int(stmt, 0);
        const char *artistName = sqlite3_column_text(stmt, 1);

        // Print the artist information
        printf("Artist ID: %d\n", artistId);
        printf("Artist Name: %s\n\n", artistName);
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}