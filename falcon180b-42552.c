//Falcon-180B DATASET v1.0 Category: Database querying ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

#define MAX_SQL_LEN 1024
#define MAX_VALUE_LEN 1024

static int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

static char *errMsg = NULL;

static void logError(sqlite3 *db) {
    fprintf(stderr, "Error: %s\n", errMsg);
    sqlite3_free(errMsg);
    errMsg = NULL;
}

int main(int argc, char **argv) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s DATABASE\n", argv[0]);
        return 1;
    }

    rc = sqlite3_open(argv[1], &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    char sql[MAX_SQL_LEN];
    sprintf(sql, "CREATE TABLE IF NOT EXISTS test(id INTEGER PRIMARY KEY, name TEXT, age INTEGER);");
    rc = sqlite3_exec(db, sql, NULL, NULL, &zErrMsg);
    if (rc!= SQLITE_OK) {
        logError(db);
        sqlite3_close(db);
        return 1;
    }

    char insert_sql[MAX_SQL_LEN];
    sprintf(insert_sql, "INSERT INTO test(name, age) VALUES('John', 30);");
    rc = sqlite3_exec(db, insert_sql, NULL, NULL, &zErrMsg);
    if (rc!= SQLITE_OK) {
        logError(db);
        sqlite3_close(db);
        return 1;
    }

    char select_sql[MAX_SQL_LEN];
    sprintf(select_sql, "SELECT * FROM test;");
    rc = sqlite3_exec(db, select_sql, callback, NULL, &zErrMsg);
    if (rc!= SQLITE_OK) {
        logError(db);
        sqlite3_close(db);
        return 1;
    }

    sqlite3_close(db);
    return 0;
}