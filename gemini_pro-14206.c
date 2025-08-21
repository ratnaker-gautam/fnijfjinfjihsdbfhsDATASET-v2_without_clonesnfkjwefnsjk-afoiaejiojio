//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open("my_database.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM my_table WHERE name LIKE ?;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the parameter
    const char *name = "%John%";
    rc = sqlite3_bind_text(stmt, 1, name, -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    while (1) {
        rc = sqlite3_step(stmt);
        if (rc == SQLITE_ROW) {
            // Get the column values
            int id = sqlite3_column_int(stmt, 0);
            const char *name = sqlite3_column_text(stmt, 1);
            int age = sqlite3_column_int(stmt, 2);

            // Print the results
            printf("ID: %d, Name: %s, Age: %d\n", id, name, age);
        } else if (rc == SQLITE_DONE) {
            // No more rows
            break;
        } else {
            // An error occurred
            fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
            sqlite3_close(db);
            return 1;
        }
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}