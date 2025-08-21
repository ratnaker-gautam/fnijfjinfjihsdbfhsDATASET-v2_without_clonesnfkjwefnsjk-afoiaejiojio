//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <sqlite3.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUERY_LENGTH 256

// Function to handle SQLite errors
void handle_sqlite_error(int rc, sqlite3 *db) {
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQLite error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
}

// Callback function for sqlite3_exec, which prints the results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;
    
    // Open database connection
    rc = sqlite3_open("example.db", &db);
    handle_sqlite_error(rc, db);

    // Create a new table
    const char *createTableSQL = "CREATE TABLE IF NOT EXISTS Users("
                                  "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                                  "Name TEXT NOT NULL,"
                                  "Email TEXT NOT NULL UNIQUE);";
    rc = sqlite3_exec(db, createTableSQL, 0, 0, &errMsg);
    handle_sqlite_error(rc, db);

    // Insert sample data
    const char *insertSQL = "INSERT INTO Users (Name, Email) VALUES "
                            "('Alice', 'alice@example.com'),"
                            "('Bob', 'bob@example.com'),"
                            "('Charlie', 'charlie@example.com');";
    rc = sqlite3_exec(db, insertSQL, 0, 0, &errMsg);
    if (rc != SQLITE_OK && rc != SQLITE_DONE) {
        fprintf(stderr, "SQL error during insert: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Prepare a query string
    char query[MAX_QUERY_LENGTH];
    snprintf(query, MAX_QUERY_LENGTH, "SELECT * FROM Users;");

    // Execute the query and print the results
    rc = sqlite3_exec(db, query, callback, 0, &errMsg);
    handle_sqlite_error(rc, db);

    // Clean up and close the database connection
    sqlite3_close(db);
    printf("Database operations completed successfully.\n");

    return 0;
}