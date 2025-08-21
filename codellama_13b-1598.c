//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: enthusiastic
/*
 * A Database querying program in C
 *
 * This program demonstrates how to use the C standard library
 * to perform database queries and retrieve data from a database.
 *
 * Usage: ./database_query <database_name> <query>
 *
 * where <database_name> is the name of the database to query
 * and <query> is a SQL query string.
 *
 * Example: ./database_query my_database "SELECT * FROM my_table"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 3) {
        printf("Usage: %s <database_name> <query>\n", argv[0]);
        return 1;
    }

    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open(argv[1], &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, argv[2], -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Print the results
    do {
        for (int i = 0; i < sqlite3_column_count(stmt); i++) {
            printf("%s = %s\n", sqlite3_column_name(stmt, i), sqlite3_column_text(stmt, i));
        }
        printf("\n");
    } while (sqlite3_step(stmt) == SQLITE_ROW);

    // Finalize and close the statement and database
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}