//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Defines the maximum length of a SQL statement.
#define SQL_STATEMENT_MAX_LENGTH 1024

// Defines the maximum number of rows to be returned by a query.
#define MAX_ROWS 100

// Defines the maximum number of columns in a row.
#define MAX_COLUMNS 10

// Defines the maximum length of a column name.
#define COLUMN_NAME_MAX_LENGTH 32

// Defines the maximum length of a cell value.
#define CELL_VALUE_MAX_LENGTH 1024

// Declares the callback function that will be called for each row of the result set.
int callback(void *data, int argc, char **argv, char **azColName) {
    int i;

    // Prints the column names.
    for (i = 0; i < argc; i++) {
        printf("%s\t", azColName[i]);
    }

    // Prints a newline.
    printf("\n");

    // Prints the cell values.
    for (i = 0; i < argc; i++) {
        printf("%s\t", argv[i]);
    }

    // Prints a newline.
    printf("\n");

    return 0;
}

int main() {
    // Declares the database connection.
    sqlite3 *db;

    // Opens the database.
    if (sqlite3_open("database.sqlite", &db) != SQLITE_OK) {
        fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepares the SQL statement.
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, "SELECT * FROM table", -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Executes the SQL statement.
    if (sqlite3_step(stmt) != SQLITE_ROW) {
        fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prints the column names.
    for (int i = 0; i < sqlite3_column_count(stmt); i++) {
        printf("%s\t", sqlite3_column_name(stmt, i));
    }

    // Prints a newline.
    printf("\n");

    // Prints the cell values.
    for (int i = 0; i < sqlite3_column_count(stmt); i++) {
        printf("%s\t", sqlite3_column_text(stmt, i));
    }

    // Prints a newline.
    printf("\n");

    // Finalizes the SQL statement.
    sqlite3_finalize(stmt);

    // Closes the database.
    sqlite3_close(db);

    return 0;
}