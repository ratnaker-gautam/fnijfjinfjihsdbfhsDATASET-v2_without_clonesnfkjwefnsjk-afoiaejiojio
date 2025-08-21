//Falcon-180B DATASET v1.0 Category: Database querying ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function declarations
static int callback(void *data, int argc, char **argv, char **azColName);
void execute_query(sqlite3 *db, char *query);

// Main function
int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    // Open database
    rc = sqlite3_open("example.db", &db);
    if(rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    // Create table
    char *sql = "CREATE TABLE IF NOT EXISTS users("
                    "id INTEGER PRIMARY KEY,"
                    "name TEXT,"
                    "age INTEGER);";
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    // Insert data
    char *insert_query = "INSERT INTO users(id, name, age) VALUES(1, 'John', 25);";
    execute_query(db, insert_query);

    // Update data
    char *update_query = "UPDATE users SET age = 30 WHERE id = 1;";
    execute_query(db, update_query);

    // Delete data
    char *delete_query = "DELETE FROM users WHERE id = 1;";
    execute_query(db, delete_query);

    // Select data
    char *select_query = "SELECT * FROM users;";
    execute_query(db, select_query);

    // Close database
    sqlite3_close(db);
    return 0;
}

// Callback function for query results
static int callback(void *data, int argc, char **argv, char **azColName) {
    for(int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a query and print results
void execute_query(sqlite3 *db, char *query) {
    char *errMsg = 0;
    int rc;

    // Execute query
    rc = sqlite3_exec(db, query, callback, 0, &errMsg);
    if(rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }
}