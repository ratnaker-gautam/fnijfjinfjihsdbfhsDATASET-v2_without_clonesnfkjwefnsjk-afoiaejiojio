//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(int argc, char *argv[])
{
    sqlite3 *db;
    char *errmsg = 0;
    int rc;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s database.db\n", argv[0]);
        exit(1);
    }

    rc = sqlite3_open(argv[1], &db);
    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    char *query = "SELECT name, age, email FROM people WHERE age > 30";
    char *zErrMsg = 0;
    int rc1;
    sqlite3_stmt *stmt;

    rc1 = sqlite3_prepare(db, query, -1, &stmt, &zErrMsg);
    if (rc1!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_step(stmt);
    while (rc == SQLITE_ROW) {
        char *name = sqlite3_column_text(stmt, 0);
        int age = sqlite3_column_int(stmt, 1);
        char *email = sqlite3_column_text(stmt, 2);

        printf("%s, %d, %s\n", name, age, email);

        rc = sqlite3_step(stmt);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}