//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A simple C program to demonstrate database querying using SQLite3

// Define the database file name
const char *DB_FILE = "mydb.db";

// Define the SQL query to execute
const char *QUERY = "SELECT * FROM users WHERE age > 20";

// Main function
int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, QUERY, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Execute the SQL statement
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Print the results
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}