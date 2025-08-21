//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    if (sqlite3_open("test.db", &db)!= SQLITE_OK) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    if (sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS users(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, age INTEGER)", 0, 0, &zErrMsg)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, "INSERT INTO users(name, age) VALUES(?,?)", -1, &stmt, 0)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    if (sqlite3_bind_text(stmt, 1, "John", -1, SQLITE_TRANSIENT)!= SQLITE_OK ||
        sqlite3_bind_int(stmt, 2, 30)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    if (sqlite3_step(stmt)!= SQLITE_DONE) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }

    sqlite3_stmt *stmt2;
    if (sqlite3_prepare_v2(db, "SELECT * FROM users", -1, &stmt2, 0)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt2);
        sqlite3_close(db);
        exit(1);
    }

    while (sqlite3_step(stmt2)!= SQLITE_DONE) {
        printf("%d %s %d\n", sqlite3_column_int(stmt2, 0), sqlite3_column_text(stmt2, 1), sqlite3_column_int(stmt2, 2));
    }

    if (sqlite3_finalize(stmt2)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    if (sqlite3_finalize(stmt)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    if (sqlite3_close(db)!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    return 0;
}