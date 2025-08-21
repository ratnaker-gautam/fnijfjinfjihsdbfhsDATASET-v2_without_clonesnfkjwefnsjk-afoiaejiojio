//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: complete
/*
 * Example C Program to Query a Database
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open("database.db", &db);
    if (rc) {
        printf("Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    char *query = "SELECT * FROM table_name WHERE column_name = 'value';";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        printf("Cannot prepare query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        printf("No rows returned\n");
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Print the results
    printf("Query results:\n");
    while (rc == SQLITE_ROW) {
        printf("Column 1: %s\n", sqlite3_column_text(stmt, 0));
        printf("Column 2: %s\n", sqlite3_column_text(stmt, 1));
        rc = sqlite3_step(stmt);
    }

    // Finalize and close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}