//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Database connection and statement handles
sqlite3 *db;
sqlite3_stmt *stmt;

int main(int argc, char **argv)
{
    // Open the database
    int rc = sqlite3_open("grateful.db", &db);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could not open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the statement
    const char *sql = "SELECT * FROM songs WHERE title LIKE ? OR artist LIKE ?";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could not prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Bind the search term to the statement
    const char *searchTerm = "Grateful";
    rc = sqlite3_bind_text(stmt, 1, searchTerm, -1, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could not bind search term: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    rc = sqlite3_bind_text(stmt, 2, searchTerm, -1, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could not bind search term: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        // Print the results
        printf("Found song:\n");
        printf("  Title: %s\n", sqlite3_column_text(stmt, 1));
        printf("  Artist: %s\n", sqlite3_column_text(stmt, 2));
        printf("  Album: %s\n", sqlite3_column_text(stmt, 3));
        printf("  Year: %d\n", sqlite3_column_int(stmt, 4));
    }
    else if (rc == SQLITE_DONE)
    {
        printf("No songs found.\n");
    }
    else
    {
        fprintf(stderr, "Could not execute query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}