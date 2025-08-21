//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: synchronous
// database_querying.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

int main(int argc, char **argv) {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;

    // Open the database
    rc = sqlite3_open("database.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the query
    char *query = "SELECT * FROM table_name WHERE column_name = 'value';";
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc) {
        fprintf(stderr, "Can't prepare query: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the query
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Query failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Print the results
    printf("Query returned %d rows\n", sqlite3_column_count(stmt));
    for (int i = 0; i < sqlite3_column_count(stmt); i++) {
        printf("%s: %s\n", sqlite3_column_name(stmt, i), sqlite3_column_text(stmt, i));
    }

    // Clean up
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}