//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Custom data structure to store query results
typedef struct {
    int id;
    char *name;
    int age;
} Person;

// Recursive function to traverse the result set and print the data
void print_results(sqlite3_stmt *stmt, int depth) {
    // Base case: end of result set
    if (sqlite3_step(stmt) != SQLITE_ROW) {
        return;
    }

    // Print the current row's data with indentation
    for (int i = 0; i < depth; i++) {
        printf(" ");
    }
    printf("%d | %s | %d\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 1), sqlite3_column_int(stmt, 2));

    // Recursively print the next row's data
    print_results(stmt, depth + 1);
}

// Main function
int main() {
    // Open the database
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc = sqlite3_open("people.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Prepare the query
    const char *sql = "SELECT * FROM people";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return EXIT_FAILURE;
    }

    // Execute the query and print the results
    print_results(stmt, 0);

    // Finalize the statement and close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return EXIT_SUCCESS;
}