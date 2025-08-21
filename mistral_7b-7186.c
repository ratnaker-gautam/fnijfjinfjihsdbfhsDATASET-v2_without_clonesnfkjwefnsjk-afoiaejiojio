//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Callback function for handling query results
static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

int main(void) {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Open database file
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create table if not exists
    char *sql_create_table = "CREATE TABLE IF NOT EXISTS users (" \
                             "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                             "username TEXT NOT NULL," \
                             "age INTEGER NOT NULL," \
                             "city TEXT);";

    rc = sqlite3_exec(db, sql_create_table, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Insert sample data
    char *sql_insert = "INSERT INTO users (username, age, city) VALUES" \
                       "('John Doe', 25, 'New York')," \
                       "('Jane Doe', 30, 'Los Angeles')," \
                       "('Mike Smith', 45, 'Chicago');";

    rc = sqlite3_exec(db, sql_insert, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    // Query data
    char *sql_select = "SELECT id, username, age, city FROM users;" \
                       "ORDER BY age;";

    rc = sqlite3_exec(db, sql_select, callback, 0, &zErrMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
        sqlite3_close(db);
        return 1;
    }

    sqlite3_close(db);
    return 0;
}