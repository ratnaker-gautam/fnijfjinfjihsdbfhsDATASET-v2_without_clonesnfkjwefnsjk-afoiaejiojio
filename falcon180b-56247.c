//Falcon-180B DATASET v1.0 Category: Database querying ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_STATEMENT 1024
#define MAX_VALUE_LENGTH 512

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char sql[MAX_SQL_STATEMENT];
    sprintf(sql, "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);");
    char *errMsg = 0;

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully\n");
    }

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, "INSERT INTO users (name, age) VALUES (?,?);", -1, &stmt, 0);
    sqlite3_bind_text(stmt, 1, "John", -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, 25);

    rc = sqlite3_step(stmt);

    if (rc!= SQLITE_DONE) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
    } else {
        printf("Record inserted successfully\n");
    }

    sqlite3_finalize(stmt);

    sqlite3_close(db);
    return 0;
}