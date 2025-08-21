//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DB_FILE "mydatabase.sqlite"

// Function to print the results of a query
void print_results(sqlite3_stmt *stmt) {
    int column_count = sqlite3_column_count(stmt);
    int row_count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        row_count++;
        printf("Row %d:\n", row_count);
        for (int i = 0; i < column_count; i++) {
            const char *column_name = sqlite3_column_name(stmt, i);
            const char *column_value = sqlite3_column_text(stmt, i);
            printf("  %s: %s\n", column_name, column_value);
        }
    }
    sqlite3_finalize(stmt);
}

// Function to execute a query and print the results
void execute_query(sqlite3 *db, const char *query) {
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) == SQLITE_OK) {
        print_results(stmt);
    } else {
        fprintf(stderr, "Error executing query: %s\n", sqlite3_errmsg(db));
    }
}

// Function to create a table
void create_table(sqlite3 *db) {
    const char *query = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
    execute_query(db, query);
}

// Function to insert data into a table
void insert_data(sqlite3 *db) {
    const char *query = "INSERT INTO users (name, age) VALUES ('Alice', 25)";
    execute_query(db, query);
}

// Function to update data in a table
void update_data(sqlite3 *db) {
    const char *query = "UPDATE users SET age = 26 WHERE name = 'Alice'";
    execute_query(db, query);
}

// Function to delete data from a table
void delete_data(sqlite3 *db) {
    const char *query = "DELETE FROM users WHERE name = 'Alice'";
    execute_query(db, query);
}

// Function to close the database
void close_database(sqlite3 *db) {
    sqlite3_close(db);
}

int main() {
    // Open the database
    sqlite3 *db;
    if (sqlite3_open(DB_FILE, &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create the table
    create_table(db);

    // Insert data into the table
    insert_data(db);

    // Update data in the table
    update_data(db);

    // Delete data from the table
    delete_data(db);

    // Close the database
    close_database(db);

    return 0;
}