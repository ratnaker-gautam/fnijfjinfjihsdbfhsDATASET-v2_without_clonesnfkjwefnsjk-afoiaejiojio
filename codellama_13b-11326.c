//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: accurate
// Database querying program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
    // Define variables for database connection and query
    sqlite3 *db;
    char *err_msg = 0;
    char *sql = "SELECT * FROM employees WHERE age > 30";
    sqlite3_stmt *stmt;

    // Connect to the database
    int rc = sqlite3_open("employees.db", &db);
    if (rc) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare query: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to execute query: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Print the results
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        printf("%d, %s, %d\n", id, name, age);
    }

    // Close the database connection
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}