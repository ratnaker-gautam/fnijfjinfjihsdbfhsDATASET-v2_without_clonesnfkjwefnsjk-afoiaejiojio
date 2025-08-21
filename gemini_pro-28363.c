//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 1024

typedef struct {
    char *query;
    sqlite3_stmt *stmt;
} Query;

int main(void) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    Query query;

    rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    query.query = "SELECT * FROM test";

    rc = sqlite3_prepare_v2(db, query.query, -1, &query.stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(query.stmt);
        sqlite3_close(db);
        return 1;
    }

    while (1) {
        int c;

        c = sqlite3_step(query.stmt);
        if (c == SQLITE_ROW) {
            int i;

            for (i = 0; i < sqlite3_column_count(query.stmt); i++) {
                printf("%s = %s\n", sqlite3_column_name(query.stmt, i), sqlite3_column_text(query.stmt, i));
            }
        } else if (c == SQLITE_DONE) {
            break;
        } else {
            fprintf(stderr, "Error while executing statement: %s\n", sqlite3_errmsg(db));
            sqlite3_finalize(query.stmt);
            sqlite3_close(db);
            return 1;
        }
    }

    sqlite3_finalize(query.stmt);
    sqlite3_close(db);

    return 0;
}