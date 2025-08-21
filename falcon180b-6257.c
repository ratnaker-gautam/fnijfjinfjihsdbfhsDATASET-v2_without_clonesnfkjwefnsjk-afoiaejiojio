//Falcon-180B DATASET v1.0 Category: Database querying ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

// Function to execute SQL queries and return result set
int execute_query(sqlite3 *db, char *sql, int (*callback)(void*, int, char**, char**)) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    }

    return rc;
}

// Callback function to print result set
int print_result_set(void *data, int argc, char **argv, char **azColName) {
    int i;

    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i]? argv[i] : "NULL");
    }

    printf("\n");

    return 0;
}

int main() {
    sqlite3 *db;
    int rc;

    // Open database
    rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table if not exists
    char *sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER);";
    rc = execute_query(db, sql, print_result_set);

    // Insert records
    sql = "INSERT INTO users (name, age) VALUES ('John', 30);";
    rc = execute_query(db, sql, print_result_set);

    sql = "INSERT INTO users (name, age) VALUES ('Jane', 25);";
    rc = execute_query(db, sql, print_result_set);

    // Update record
    sql = "UPDATE users SET age = 31 WHERE name = 'John';";
    rc = execute_query(db, sql, print_result_set);

    // Select records
    sql = "SELECT * FROM users;";
    rc = execute_query(db, sql, print_result_set);

    // Delete record
    sql = "DELETE FROM users WHERE name = 'John';";
    rc = execute_query(db, sql, print_result_set);

    // Close database
    sqlite3_close(db);

    return 0;
}