//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_FILE "chinook.db"

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;
    const char *sql;
    char *zErrMsg = 0;
    int num_rows = 0;
    int num_cols = 0;

    // Open the database
    rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL statement
    sql = "SELECT * FROM artists ORDER BY name";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Get the number of columns in the result set
    num_cols = sqlite3_column_count(stmt);

    // Print the column names
    for (int i = 0; i < num_cols; i++) {
        printf("%s\t", sqlite3_column_name(stmt, i));
    }
    printf("\n");

    // Step through the results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        num_rows++;

        // Print the column values
        for (int i = 0; i < num_cols; i++) {
            printf("%s\t", sqlite3_column_text(stmt, i));
        }
        printf("\n");
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}