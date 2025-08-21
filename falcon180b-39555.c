//Falcon-180B DATASET v1.0 Category: Database querying ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to execute SQL queries and return the result
int execute_query(sqlite3 *db, char *sql, int (*callback)(void*, int, char**, char**)) {
    char *errMsg = NULL;
    int rc;

    rc = sqlite3_exec(db, sql, callback, NULL, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    return rc;
}

// Callback function to print the query results
int print_results(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

int main() {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    // Create a table
    char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    rc = execute_query(db, sql, print_results);

    // Insert some data
    sql = "INSERT INTO users (name, age) VALUES ('John', 30);";
    rc = execute_query(db, sql, print_results);

    sql = "INSERT INTO users (name, age) VALUES ('Jane', 25);";
    rc = execute_query(db, sql, print_results);

    // Update a record
    sql = "UPDATE users SET age = 31 WHERE name = 'John';";
    rc = execute_query(db, sql, print_results);

    // Delete a record
    sql = "DELETE FROM users WHERE name = 'Jane';";
    rc = execute_query(db, sql, print_results);

    // Select all records
    sql = "SELECT * FROM users;";
    rc = execute_query(db, sql, print_results);

    // Close the database
    sqlite3_close(db);

    return 0;
}