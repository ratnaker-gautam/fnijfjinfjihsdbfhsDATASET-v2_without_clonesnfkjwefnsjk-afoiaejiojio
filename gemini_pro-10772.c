//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    char *zSql;
    int rc;
    int i, j;
    char **azResult;
    int nCols;
    int nRows;

    rc = sqlite3_open("chinook.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    zSql = "SELECT * FROM employees;";

    rc = sqlite3_prepare(db, zSql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        nCols = sqlite3_column_count(stmt);
        printf("%d columns in result\n", nCols);
        for (i = 0; i < nCols; i++) {
            printf("%s\t", sqlite3_column_name(stmt, i));
        }
        printf("\n");
        while (rc == SQLITE_ROW) {
            for (j = 0; j < nCols; j++) {
                printf("%s\t", sqlite3_column_text(stmt, j));
            }
            printf("\n");
            rc = sqlite3_step(stmt);
        }
    } else if (rc == SQLITE_DONE) {
        printf("No data returned\n");
    } else {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}