//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "sqlite3.h"

int main() {
    // Ye olde database connection
    sqlite3 *db;
    // Ye olde error message
    char *zErrMsg = 0;

    // Open ye olde database
    int rc = sqlite3_open("ye_olde_database.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Could not open ye olde database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Ye olde SQL query
    char *zSql = "SELECT * FROM YeOldeTable WHERE Name LIKE '%%';";
    // Ye olde prepared statement
    sqlite3_stmt *pStmt;
    // Prepare ye olde statement
    rc = sqlite3_prepare_v2(db, zSql, -1, &pStmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Could not prepare ye olde statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind parameters to ye olde statement
    rc = sqlite3_bind_text(pStmt, 1, "%%", -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Could not bind parameters to ye olde statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Step through ye olde results
    while ((rc = sqlite3_step(pStmt)) == SQLITE_ROW) {
        // Fetch ye olde columns
        int id = sqlite3_column_int(pStmt, 0);
        char *name = sqlite3_column_text(pStmt, 1);
        int age = sqlite3_column_int(pStmt, 2);

        // Print ye olde results
        printf("ID: %d\n", id);
        printf("Name: %s\n", name);
        printf("Age: %d\n\n", age);
    }

    // Finalize ye olde statement
    sqlite3_finalize(pStmt);

    // Close ye olde database
    sqlite3_close(db);

    return 0;
}