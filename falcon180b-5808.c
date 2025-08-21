//Falcon-180B DATASET v1.0 Category: Database querying ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);
static char *errMsg = 0;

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
    char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    // Insert records
    sql = "INSERT INTO users (name, age) VALUES ('John Doe', 30);";
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    sql = "INSERT INTO users (name, age) VALUES ('Jane Doe', 25);";
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    // Query data
    char *sql_query = "SELECT * FROM users WHERE age > 25;";
    rc = sqlite3_exec(db, sql_query, callback, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    sqlite3_close(db);
    return 0;
}

// Callback function to print query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i=0; i<argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}