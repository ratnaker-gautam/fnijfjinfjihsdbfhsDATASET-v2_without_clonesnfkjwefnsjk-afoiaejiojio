//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sqlite3.h>

int main(int argc, char *argv[])
{
    // Open the database
    sqlite3 *db;
    if (sqlite3_open("test.db", &db) != SQLITE_OK)
    {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the query
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, "SELECT * FROM people WHERE name LIKE ?;", -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Bind the search string to the query
    if (sqlite3_bind_text(stmt, 1, "%brave%", -1, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Error binding search string: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Execute the query
    if (sqlite3_step(stmt) != SQLITE_ROW)
    {
        // No results found
        fprintf(stderr, "No results found\n");
        return 0;
    }

    // Print the results
    printf("Brave people:\n");
    do
    {
        printf("  - %s\n", sqlite3_column_text(stmt, 1));
    } while (sqlite3_step(stmt) == SQLITE_ROW);

    // Finalize the query
    if (sqlite3_finalize(stmt) != SQLITE_OK)
    {
        fprintf(stderr, "Error finalizing query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Close the database
    if (sqlite3_close(db) != SQLITE_OK)
    {
        fprintf(stderr, "Error closing database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    return 0;
}