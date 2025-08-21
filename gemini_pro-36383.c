//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Define the database file name
#define DB_FILE "test.db"

// Define the SQL query to execute
#define SQL_QUERY "SELECT * FROM test_table WHERE name = ?"

int main(int argc, char *argv[]) {
    // Check if the user provided a name to search for
    if (argc != 2) {
        printf("Usage: %s <name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the database connection
    sqlite3 *db;
    int rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Bind the user-provided name to the SQL statement
    rc = sqlite3_bind_text(stmt, 1, argv[1], -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Execute the SQL statement
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Print the result
        printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
    } else if (rc == SQLITE_DONE) {
        // No results found
        printf("No results found for the given name.\n");
    } else {
        // An error occurred
        fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return EXIT_SUCCESS;
}