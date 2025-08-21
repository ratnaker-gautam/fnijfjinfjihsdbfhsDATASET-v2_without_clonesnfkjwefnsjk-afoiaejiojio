//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: statistical
/*
 * Example C program for database querying
 *
 * This program demonstrates how to perform a database query in C
 * using the SQLITE3 library.
 */

#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Open the database
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(1);
    }

    // Prepare the SQL query
    char *sql = "SELECT * FROM mytable WHERE name = 'Alice'";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare SQL statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Execute the SQL query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Failed to execute SQL query: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Print the results
    while (rc == SQLITE_ROW) {
        printf("Name: %s\n", sqlite3_column_text(stmt, 0));
        printf("Age: %d\n", sqlite3_column_int(stmt, 1));
        rc = sqlite3_step(stmt);
    }

    // Clean up
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return(0);
}