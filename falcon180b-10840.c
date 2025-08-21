//Falcon-180B DATASET v1.0 Category: Database querying ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "example.db"
#define TABLE_NAME "employees"
#define CREATE_TABLE_SQL \
    "CREATE TABLE IF NOT EXISTS " TABLE_NAME "(" \
    "id INTEGER PRIMARY KEY AUTOINCREMENT," \
    "name TEXT NOT NULL," \
    "position TEXT," \
    "salary REAL);"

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

    if (sqlite3_open(DB_NAME, &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    if (sqlite3_exec(db, CREATE_TABLE_SQL, NULL, NULL, &errMsg)) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    char *sql = "INSERT INTO " TABLE_NAME " (name, position, salary) VALUES ('John Doe', 'Software Engineer', 75000);";
    if (sqlite3_exec(db, sql, NULL, NULL, &errMsg)) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sql = "SELECT * FROM " TABLE_NAME;
    if (sqlite3_exec(db, sql, callback, NULL, &errMsg)) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);
    return 0;
}