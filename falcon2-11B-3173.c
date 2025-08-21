//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: minimalist
#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;

    // Open database
    char *zErrMsg = NULL;
    rc = sqlite3_open("test.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    // Create table
    rc = sqlite3_exec(db, "CREATE TABLE mytable (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", NULL, NULL, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't create table: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    // Insert data
    rc = sqlite3_exec(db, "INSERT INTO mytable VALUES(1, 'John Doe', 25)", NULL, NULL, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't insert record: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_exec(db, "INSERT INTO mytable VALUES(2, 'Jane Smith', 30)", NULL, NULL, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't insert record: %s\n", zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    // Query data
    rc = sqlite3_prepare(db, "SELECT * FROM mytable", -1, &stmt, NULL);
    if (rc) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    rc = sqlite3_step(stmt);
    while (rc == SQLITE_ROW) {
        printf("%d, %s, %d\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 1), sqlite3_column_int(stmt, 2));
        rc = sqlite3_step(stmt);
    }

    // Close database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}