//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_NAME_LEN 100

int main() {
    // Connect to the database
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    // Create a table if it doesn't exist
    char *sql = "CREATE TABLE IF NOT EXISTS customers (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't create table: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    // Insert some data
    sql = "INSERT INTO customers (name, age) VALUES ('John Doe', 25)";
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't insert data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    // Select some data
    sql = "SELECT * FROM customers WHERE name = 'John Doe'";
    rc = sqlite3_exec(db, sql, 0, 0, &zErrMsg);
    if (rc) {
        fprintf(stderr, "Can't select data: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        exit(1);
    }

    // Close the database connection
    sqlite3_close(db);

    return 0;
}