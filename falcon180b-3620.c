//Falcon-180B DATASET v1.0 Category: Database querying ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_NAME "test.db"

// Function to execute SQL query and print results
void execute_query(sqlite3 *db, const char *sql) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, sql, NULL, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        printf("Query executed successfully\n");
    }
}

// Function to create table in database
void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS users(" \
                      "id INTEGER PRIMARY KEY AUTOINCREMENT," \
                      "name TEXT NOT NULL," \
                      "age INTEGER NOT NULL);";

    execute_query(db, sql);
}

// Function to insert data into table
void insert_data(sqlite3 *db) {
    const char *sql = "INSERT INTO users(name, age) VALUES('John', 30);";

    execute_query(db, sql);
}

// Function to update data in table
void update_data(sqlite3 *db) {
    const char *sql = "UPDATE users SET age = 31 WHERE name = 'John';";

    execute_query(db, sql);
}

// Function to delete data from table
void delete_data(sqlite3 *db) {
    const char *sql = "DELETE FROM users WHERE name = 'John';";

    execute_query(db, sql);
}

// Function to select data from table
void select_data(sqlite3 *db) {
    const char *sql = "SELECT * FROM users;";

    execute_query(db, sql);
}

int main() {
    sqlite3 *db;
    int rc;

    // Open database
    rc = sqlite3_open(DB_NAME, &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    create_table(db);

    // Insert data
    insert_data(db);

    // Update data
    update_data(db);

    // Delete data
    delete_data(db);

    // Select data
    select_data(db);

    // Close database
    sqlite3_close(db);

    return 0;
}