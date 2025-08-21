//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to handle SQL query execution and result display
void execute_query(sqlite3 *db, const char *query) {
    char *err_msg = 0;
    sqlite3_stmt *stmt;

    // Preparing the SQL statement
    if (sqlite3_prepare_v2(db, query, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Executing the SQL statement and fetching results
    printf("Query results:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int num_columns = sqlite3_column_count(stmt);
        for (int i = 0; i < num_columns; i++) {
            const char *value = (const char *)sqlite3_column_text(stmt, i);
            printf("%s\t", value ? value : "NULL");
        }
        printf("\n");
    }

    // Cleaning up
    sqlite3_finalize(stmt);
}

// Function to open or create a database
sqlite3* open_database(const char *filename) {
    sqlite3 *db;
    if (sqlite3_open(filename, &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    return db;
}

// Function to create a sample table and insert data
void setup_database(sqlite3 *db) {
    const char *sql_create_table = "CREATE TABLE IF NOT EXISTS employees (" \
                                    "Id INTEGER PRIMARY KEY, " \
                                    "Name TEXT NOT NULL, " \
                                    "Position TEXT NOT NULL);";

    const char *sql_insert_data = "INSERT INTO employees (Name, Position) VALUES " \
                                   "('Alice', 'Developer'), " \
                                   "('Bob', 'Manager'), " \
                                   "('Charlie', 'Designer');";
    
    char *err_msg = 0;

    // Execute table creation
    if (sqlite3_exec(db, sql_create_table, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", err_msg);
        sqlite3_free(err_msg);
    }

    // Execute data insertion
    if (sqlite3_exec(db, sql_insert_data, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "Failed to insert data: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Main entry point of the program
int main(int argc, char *argv[]) {
    const char *db_filename = "company.db";
    
    // Open the database
    sqlite3 *db = open_database(db_filename);
    if (db == NULL) {
        return EXIT_FAILURE; // Exit if database can't be opened
    }

    // Set up the database table and insert data
    setup_database(db);

    // Query the database
    const char *query = "SELECT * FROM employees;";
    execute_query(db, query);

    // Clean up and close the database
    sqlite3_close(db);
    return EXIT_SUCCESS; // Program executed successfully
}