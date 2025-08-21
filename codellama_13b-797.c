//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: realistic
/*
 * C Database Querying Example Program
 *
 * This program demonstrates how to query a database in a realistic style.
 *
 * It uses the standard C library to connect to a database, execute a query,
 * and retrieve the results.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "database.db"
#define SQL_QUERY "SELECT * FROM employees WHERE department = 'Sales'"

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;

    // Open database
    rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare query
    rc = sqlite3_prepare_v2(db, SQL_QUERY, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Query failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Print results
    do {
        printf("%s %s\n", sqlite3_column_text(stmt, 0), sqlite3_column_text(stmt, 1));
    } while (sqlite3_step(stmt) == SQLITE_ROW);

    // Finalize query
    sqlite3_finalize(stmt);

    // Close database
    sqlite3_close(db);

    return 0;
}