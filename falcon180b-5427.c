//Falcon-180B DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);
static char *errMsg = NULL;

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("test.db", &db);
    if( rc ) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                "name TEXT NOT NULL," \
                "age INTEGER NOT NULL);";
    char *errMsg = NULL;
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Insert records
    sql = "INSERT INTO users (name, age) VALUES ('John', 25);";
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sql = "INSERT INTO users (name, age) VALUES ('Jane', 30);";
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Query records
    sql = "SELECT * FROM users WHERE age > 25;";
    rc = sqlite3_exec(db, sql, callback, NULL, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Close database
    sqlite3_close(db);

    return 0;
}

static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}