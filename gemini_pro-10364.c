//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Our trusty database connection
sqlite3 *db;

// Open the database
int open_database(char *filename) {
    int rc = sqlite3_open(filename, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    return 0;
}

// Close the database
void close_database() {
    sqlite3_close(db);
}

// Prepare a statement
sqlite3_stmt *prepare_statement(char *sql) {
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return NULL;
    }
    return stmt;
}

// Bind a parameter to a statement
int bind_parameter(sqlite3_stmt *stmt, int index, char *value) {
    int rc = sqlite3_bind_text(stmt, index, value, -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot bind parameter: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    return 0;
}

// Execute a query
int execute_query(sqlite3_stmt *stmt) {
    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW && rc != SQLITE_DONE) {
        fprintf(stderr, "Cannot execute query: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    return 0;
}

// Get the value of a column
char *get_column_value(sqlite3_stmt *stmt, int index) {
    return (char *)sqlite3_column_text(stmt, index);
}

// Print the results of a query
void print_results(sqlite3_stmt *stmt) {
    int num_columns = sqlite3_column_count(stmt);
    for (int i = 0; i < num_columns; i++) {
        printf("%s\t", sqlite3_column_name(stmt, i));
    }
    printf("\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        for (int i = 0; i < num_columns; i++) {
            printf("%s\t", get_column_value(stmt, i));
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <database> <query>\n", argv[0]);
        return 1;
    }

    // Open the database
    if (open_database(argv[1])) {
        return 1;
    }

    // Prepare the statement
    sqlite3_stmt *stmt = prepare_statement(argv[2]);
    if (!stmt) {
        return 1;
    }

    // Bind the parameters
    for (int i = 3; i < argc; i++) {
        if (bind_parameter(stmt, i - 2, argv[i])) {
            return 1;
        }
    }

    // Execute the query
    if (execute_query(stmt)) {
        return 1;
    }

    // Print the results
    print_results(stmt);

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    close_database();

    return 0;
}