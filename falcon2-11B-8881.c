//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sqlite3.h>

static int compare_func(const void *a, const void *b)
{
    return strcmp((const char *)a, (const char *)b);
}

int main(int argc, char *argv[])
{
    // Initialize the SQLite3 library
    sqlite3 *db;
    if (sqlite3_open(":memory:", &db)!= SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        exit(EXIT_FAILURE);
    }

    // Create a table with a single column
    if (sqlite3_exec(db, "CREATE TABLE users(name TEXT)", NULL, NULL, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    // Insert some data into the table
    if (sqlite3_exec(db, "INSERT INTO users(name) VALUES('John')", NULL, NULL, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    if (sqlite3_exec(db, "INSERT INTO users(name) VALUES('Jane')", NULL, NULL, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    // Create an index on the name column
    if (sqlite3_exec(db, "CREATE INDEX idx_name ON users(name)", NULL, NULL, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error creating index: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    // Find all records with name starting with 'J'
    if (sqlite3_exec(db, "SELECT name FROM users WHERE name LIKE 'J%'", NULL, compare_func, NULL)!= SQLITE_OK) {
        fprintf(stderr, "Error selecting data: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }

    // Free the memory allocated by the SQLite library
    sqlite3_finalize(db);

    return 0;
}