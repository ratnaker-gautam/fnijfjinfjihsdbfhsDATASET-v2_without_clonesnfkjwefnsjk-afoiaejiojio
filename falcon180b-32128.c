//Falcon-180B DATASET v1.0 Category: Database querying ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function prototypes
static int callback(void *NotUsed, int argc, char **argv, char **azColName);

int main(void) {
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;

    // Open the database
    rc = sqlite3_open("example.db", &db);
    if( rc ){
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a table
    char *sql = "CREATE TABLE IF NOT EXISTS users("
                  "id INTEGER PRIMARY KEY,"
                  "name TEXT,"
                  "age INTEGER);";
    char *errMsg = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Insert some data
    sql = "INSERT INTO users(name, age) VALUES('John', 30);";
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Select data from the table
    sql = "SELECT * FROM users;";
    rc = sqlite3_exec(db, sql, callback, 0, &errMsg);
    if( rc!= SQLITE_OK ){
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Close the database
    sqlite3_close(db);
    return 0;
}

static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++){
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}