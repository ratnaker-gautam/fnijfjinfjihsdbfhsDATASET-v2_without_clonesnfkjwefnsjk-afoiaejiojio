//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: intelligent
/*
* Example C Database Querying Program
*
* This program demonstrates how to perform basic database queries using the C programming language.
* It uses the SQLITE database library to connect to a local database and perform queries.
*/

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int main() {
    // Open a connection to the database
    sqlite3 *db;
    char *err_msg = 0;
    int rc = sqlite3_open("example.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create a statement to perform a SELECT query
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT * FROM customers", -1, &stmt, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query and print the results
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("ID: %d\n", sqlite3_column_int(stmt, 0));
        printf("Name: %s\n", sqlite3_column_text(stmt, 1));
        printf("Age: %d\n", sqlite3_column_int(stmt, 2));
        printf("Address: %s\n", sqlite3_column_text(stmt, 3));
        printf("City: %s\n", sqlite3_column_text(stmt, 4));
        printf("State: %s\n", sqlite3_column_text(stmt, 5));
        printf("Zip: %s\n", sqlite3_column_text(stmt, 6));
        printf("\n");
    }

    // Clean up and close the database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}