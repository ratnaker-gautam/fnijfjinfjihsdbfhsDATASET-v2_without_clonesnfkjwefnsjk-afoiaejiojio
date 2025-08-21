//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Custom callback function to handle query results
typedef struct {
    int column_count;
    sqlite3_stmt *statement;
} query_result;

int callback(void *data, int argc, char **argv, char **azColName) {
    query_result *result = (query_result *) data;

    // Update result structure with column count if this is the first result row
    if (result->column_count == 0) {
        result->column_count = argc;
    }

    // Print each column value in a satisfied style
    for (int i = 0; i < argc; ++i) {
        printf("\033[1;32m%s:\033[0m %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    return 0;
}

int main(void) {
    sqlite3 *db;
    int rc;

    // Open the database file with read-only access
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a new table if it doesn't exist
    char *create_table_sql = "CREATE TABLE IF NOT EXISTS users ("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "name TEXT NOT NULL,"
                             "age INTEGER NOT NULL);";

    rc = sqlite3_exec(db, create_table_sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Insert some records into the table
    char *insert_sql = "INSERT INTO users (name, age) VALUES ('John Doe', 30);";
    rc = sqlite3_exec(db, insert_sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute a SELECT query and print the results in a satisfied style
    query_result result;
    char *select_sql = "SELECT name, age FROM users;";
    rc = sqlite3_exec(db, select_sql, callback, &result, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Close the database connection
    sqlite3_close(db);

    return 0;
}