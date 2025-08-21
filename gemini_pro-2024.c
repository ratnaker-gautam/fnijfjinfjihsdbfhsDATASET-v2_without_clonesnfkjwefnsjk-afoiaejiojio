//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;
    const char *sql;
    char *errMsg = 0;
    int nrows, ncols;
    char **result;

    // Open the database
    rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the statement
    sql = "SELECT * FROM test_table;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Get the number of rows and columns
    nrows = sqlite3_data_count(stmt);
    ncols = sqlite3_column_count(stmt);

    // Allocate memory for the results
    result = malloc(sizeof(char *) * nrows * ncols);
    if (result == NULL) {
        fprintf(stderr, "Cannot allocate memory for results\n");
        sqlite3_close(db);
        return 1;
    }

    // Get the results
    for (int i = 0; i < nrows; i++) {
        for (int j = 0; j < ncols; j++) {
            result[i * ncols + j] = (char *)sqlite3_column_text(stmt, j);
        }
    }

    // Print the results
    for (int i = 0; i < nrows; i++) {
        for (int j = 0; j < ncols; j++) {
            printf("%s ", result[i * ncols + j]);
        }
        printf("\n");
    }

    // Free the memory
    free(result);

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}