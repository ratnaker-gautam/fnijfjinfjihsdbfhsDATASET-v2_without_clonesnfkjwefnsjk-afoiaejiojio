//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define MAX_COLUMNS 10
#define MAX_LEN 80

typedef struct {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;
    char errMsg[MAX_LEN];
} sqlite_st;

void callback(void *data, int argc, char **argv, char **azColName) {
    sqlite_st *db = (sqlite_st *)data;
    for (int i = 0; i < argc; ++i) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
        if (i == argc - 1) {
            db->rc = sqlite3_finalize(db->stmt);
        }
    }
}

int main(void) {
    sqlite_st db;
    char *zErrMsg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                      "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "name TEXT NOT NULL," \
                      "age INTEGER);";

    db.db = sqlite3_open("example.db", &zErrMsg);
    if (db.db == 0) {
        fprintf(stderr, "Can't open database: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        return 1;
    }

    db.rc = sqlite3_exec(db.db, sql, callback, &db, &zErrMsg);
    if (db.rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Table created successfully\n");
    }

    sql = "INSERT INTO users(name, age) VALUES('Alice', 25);";
    db.rc = sqlite3_exec(db.db, sql, callback, &db, &zErrMsg);
    if (db.rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    sql = "SELECT name, age FROM users;";
    db.stmt = sqlite3_prepare_v2(db.db, sql, -1, &db.rc, NULL);
    if (db.stmt) {
        while (sqlite3_step(db.stmt) == SQLITE_ROW) {
            const char *name = sqlite3_column_text(db.stmt, 0);
            int age = sqlite3_column_int(db.stmt, 1);
            printf("Name: %s, Age: %d\n", name, age);
        }
    } else {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db.db));
    }

    sqlite3_finalize(db.stmt);
    sqlite3_close(db.db);

    return 0;
}