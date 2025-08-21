//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;
    const char *sql;
    char *zErrMsg = 0;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s DATABASE SQL QUERY\n", argv[0]);
        return(1);
    }

    // Open the database
    rc = sqlite3_open(argv[1], &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Prepare the SQL statement
    sql = argv[2];
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Bind the QUERY parameter
    rc = sqlite3_bind_text(stmt, 1, argv[3], -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Execute the SQL statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Cannot execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return(1);
    }

    // Print the results
    while (rc == SQLITE_ROW) {
        printf("%s\n", sqlite3_column_text(stmt, 0));
        rc = sqlite3_step(stmt);
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return 0;
}