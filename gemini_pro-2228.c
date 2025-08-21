//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
    // Initialize the database connection
    sqlite3 *db;
    int rc = sqlite3_open("mydb.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the SQL statement
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM mytable WHERE name LIKE ? AND age > ?;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Bind the parameters
    const char *name = "%John%";
    int age = 30;
    rc = sqlite3_bind_text(stmt, 1, name, -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding name parameter: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    rc = sqlite3_bind_int(stmt, 2, age);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding age parameter: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Get the results
    while (rc == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        printf("%d %s %d\n", id, name, age);

        rc = sqlite3_step(stmt);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}