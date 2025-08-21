//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: scientific
/*
 * C Database Querying Example Program
 *
 * This program demonstrates how to use the C language to query a database.
 *
 * It uses the following libraries:
 *  - `sqlite3` for interacting with a SQLite database
 *  - `stdio.h` for input/output operations
 *
 * The program prompts the user for a search query, and then searches the database for
 * records that match the query. If any records are found, they are printed to the
 * console.
 */

#include <stdio.h>
#include <sqlite3.h>

#define DATABASE_FILE "example.db"

int main() {
    // Initialize the SQLite database
    sqlite3 *db;
    int rc = sqlite3_open(DATABASE_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prompt the user for a search query
    char query[100];
    printf("Enter search query: ");
    fgets(query, sizeof(query), stdin);

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM example_table WHERE name LIKE ?", -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the query parameter to the SQL statement
    rc = sqlite3_bind_text(stmt, 1, query, -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the SQL statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Print the results
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("Name: %s\n", sqlite3_column_text(stmt, 0));
        printf("Age: %s\n", sqlite3_column_text(stmt, 1));
        printf("Email: %s\n", sqlite3_column_text(stmt, 2));
    }

    // Finalize the statement and close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}