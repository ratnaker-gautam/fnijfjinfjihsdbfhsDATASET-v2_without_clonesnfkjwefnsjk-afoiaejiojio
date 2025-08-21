//Falcon-180B DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_NAME "example.db"
#define TABLE_NAME "users"
#define CREATE_TABLE_SQL \
    "CREATE TABLE IF NOT EXISTS " TABLE_NAME "(" \
    "id INTEGER PRIMARY KEY," \
    "name TEXT NOT NULL," \
    "age INTEGER NOT NULL," \
    "email TEXT NOT NULL UNIQUE" \
    ");"

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = NULL;
    int rc;

    rc = sqlite3_open(DB_NAME, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char *sql = CREATE_TABLE_SQL;
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully\n");
    }

    sqlite3_close(db);

    return 0;
}