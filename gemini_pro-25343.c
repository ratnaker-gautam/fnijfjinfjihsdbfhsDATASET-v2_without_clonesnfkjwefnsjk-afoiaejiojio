//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sqlite3.h>

#define QUERY_MAX_LENGTH 1024

int main() {
    // Initialize the database connection
    sqlite3 *db;
    int rc = sqlite3_open("cyberpunk.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL query
    char query[QUERY_MAX_LENGTH];
    snprintf(query, QUERY_MAX_LENGTH, "SELECT * FROM users WHERE name LIKE '%%s%%'", "streetkid");

    // Execute the query
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Process the query results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        char *name = (char *)sqlite3_column_text(stmt, 1);
        char *email = (char *)sqlite3_column_text(stmt, 2);
        char *password = (char *)sqlite3_column_text(stmt, 3);

        printf("ID: %d\n", id);
        printf("Name: %s\n", name);
        printf("Email: %s\n", email);
        printf("Password: %s\n", password);
        printf("\n");
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}