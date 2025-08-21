//Falcon-180B DATASET v1.0 Category: Database querying ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function prototypes
int callback(void *data, int argc, char **argv, char **azColName);
char *errMsg = NULL;

int main(int argc, char *argv[]) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open the database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        // If there is an error, print the error message
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a table if it doesn't exist
    char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                "name TEXT NOT NULL," \
                "email TEXT NOT NULL);";

    char *errMsg = NULL;
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        // If there is an error, print the error message
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    // Insert some data into the table
    sql = "INSERT INTO users(name, email) VALUES('John Doe', 'johndoe@example.com');";
    rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        // If there is an error, print the error message
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    // Query the data from the table
    char *query = "SELECT * FROM users;";
    rc = sqlite3_exec(db, query, callback, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        // If there is an error, print the error message
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }

    // Close the database
    sqlite3_close(db);

    return 0;
}

// Callback function for querying data
int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}