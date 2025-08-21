//Falcon-180B DATASET v1.0 Category: Database querying ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *data, int argc, char **argv, char **azColName);
void print_query_results(sqlite3 *db, char *sql);

// Main function
int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("test.db", &db);
    if( rc ){
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Insert data
    sql = "INSERT INTO users (name, age) VALUES ('John', 30);";
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    // Query data
    print_query_results(db, "SELECT * FROM users;");

    // Close database
    sqlite3_close(db);

    return 0;
}

// Callback function for query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++){
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to print query results
void print_query_results(sqlite3 *db, char *sql) {
    char *zErrMsg = 0;
    int rc;

    // Execute query
    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }
}