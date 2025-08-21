//Falcon-180B DATASET v1.0 Category: Database querying ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);
static char *errMsg = NULL;

// Main function
int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("example.db", &db);
    if( rc ) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, NULL, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Insert data
    sql = "INSERT INTO users (name, age) VALUES ('John', 30);";
    rc = sqlite3_exec(db, sql, NULL, 0, &errMsg);
    if( rc!= SQLITE_OK ) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Query data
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

// Callback function for query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i=0; i<argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}