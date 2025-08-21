//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

// Define the database file name
#define DATABASE_FILE "database.db"

// Define the SQL statement to create the table
#define CREATE_TABLE_SQL "CREATE TABLE IF NOT EXISTS people (id INTEGER PRIMARY KEY, name TEXT, age INTEGER, city TEXT);"

// Define the SQL statement to insert a record
#define INSERT_RECORD_SQL "INSERT INTO people (name, age, city) VALUES (?, ?, ?);"

// Define the SQL statement to query the table
#define QUERY_TABLE_SQL "SELECT * FROM people;"

int main() {
    // Open the database file
    sqlite3 *db;
    int rc = sqlite3_open(DATABASE_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create the table
    char *zErrMsg = 0;
    rc = sqlite3_exec(db, CREATE_TABLE_SQL, NULL, NULL, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Insert a record
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, INSERT_RECORD_SQL, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the values to the statement
    rc = sqlite3_bind_text(stmt, 1, "John Doe", -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding name: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_bind_int(stmt, 2, 30);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding age: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_bind_text(stmt, 3, "New York City", -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding city: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Query the table
    stmt = NULL;
    rc = sqlite3_prepare_v2(db, QUERY_TABLE_SQL, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Step through the results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const char *city = sqlite3_column_text(stmt, 3);

        // Print the results
        printf("%d %s %d %s\n", id, name, age, city);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}