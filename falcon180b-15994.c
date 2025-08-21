//Falcon-180B DATASET v1.0 Category: Database querying ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_SQL_LENGTH 1024
#define MAX_ROW_COUNT 100
#define MAX_COLUMN_NAME_LENGTH 64
#define MAX_VALUE_LENGTH 1024

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);
static char *errMsg = NULL;

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if(rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                "name TEXT NOT NULL," \
                "age INTEGER NOT NULL);";

    char *errMsg = 0;

    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Table created successfully\n");
    }

    // Insert data
    sql = "INSERT INTO users(name, age) VALUES('John', 30);";

    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Data inserted successfully\n");
    }

    // Query data
    sql = "SELECT * FROM users;";

    rc = sqlite3_exec(db, sql, callback, NULL, &errMsg);

    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        fprintf(stdout, "Data queried successfully\n");
    }

    sqlite3_close(db);
    return 0;
}

static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++) {
        fprintf(stdout, "%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    fprintf(stdout, "\n");
    return 0;
}