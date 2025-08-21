//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
    // Open a database connection
    sqlite3 *db;
    if (sqlite3_open("chinook.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare a SQL statement
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, "SELECT * FROM albums WHERE ArtistId = ?", -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Bind a parameter to the SQL statement
    int artist_id = 1;
    if (sqlite3_bind_int(stmt, 1, artist_id) != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the SQL statement
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve the column values
        int album_id = sqlite3_column_int(stmt, 0);
        const char *album_title = (const char *)sqlite3_column_text(stmt, 1);
        int artist_id = sqlite3_column_int(stmt, 2);

        // Print the column values
        printf("Album ID: %d\n", album_id);
        printf("Album Title: %s\n", album_title);
        printf("Artist ID: %d\n\n", artist_id);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}