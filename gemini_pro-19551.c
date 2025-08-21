//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "mydb.sqlite"

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM users WHERE name LIKE ?;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the parameter
    const char *pattern = "%John%";
    rc = sqlite3_bind_text(stmt, 1, pattern, strlen(pattern), SQLITE_STATIC);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Can't bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        const char *email = sqlite3_column_text(stmt, 2);

        // Print the results
        printf("%d %s %s\n", id, name, email);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}