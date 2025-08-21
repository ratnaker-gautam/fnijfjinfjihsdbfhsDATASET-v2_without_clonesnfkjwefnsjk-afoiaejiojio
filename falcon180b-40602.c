//Falcon-180B DATASET v1.0 Category: Database querying ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Function to execute SQL queries
int execute_query(sqlite3* db, char* sql) {
    char* errMsg = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "Error executing SQL query: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    return rc;
}

// Function to print query results
void print_results(sqlite3* db) {
    char* sql = "SELECT * FROM my_table;";
    int rc = execute_query(db, sql);

    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(db)) == SQLITE_ROW) {
            int id = sqlite3_column_int(db, 0);
            char* name = (char*) sqlite3_column_text(db, 1);

            printf("ID: %d, Name: %s\n", id, name);
        }
    }
}

int main() {
    sqlite3* db;
    int rc;

    // Open database
    rc = sqlite3_open("my_database.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create table
    char* sql = "CREATE TABLE IF NOT EXISTS my_table (id INTEGER PRIMARY KEY, name TEXT);";
    rc = execute_query(db, sql);

    // Insert data
    sql = "INSERT INTO my_table (id, name) VALUES (1, 'John Doe');";
    rc = execute_query(db, sql);

    // Print results
    print_results(db);

    // Close database
    sqlite3_close(db);

    return 0;
}