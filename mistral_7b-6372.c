//MISTRAL-7B DATASET v1.0 Category: Database querying ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Genius style function names
void db_open_and_query(sqlite3 *db, const char *db_path, const char *table_name, const char *query);
void db_close(sqlite3 *db);

int main() {
    sqlite3 *db; // Database handle
    int rc; // Return code

    // Genius style variable names
    char db_path[100] = "data.db";
    char table_name[50] = "users";
    char query[200] = "SELECT name, age FROM %s WHERE gender = 'M' ORDER BY age DESC;";

    // Open database and execute query
    db_open_and_query(db, db_path, table_name, query);

    // Check if query was successful
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
        sqlite3_free(sqlite3_mprintf(query, table_name));
        db_close(db);
        return 1;
    }

    // Print results
    printf("\nResults:\n");
    while (sqlite3_step(db) == SQLITE_ROW) {
        const char *name = sqlite3_column_text(db, 0);
        int age = sqlite3_column_int(db, 1);
        printf("%s (%d years old)\n", name, age);
    }

    // Close database
    db_close(db);

    return 0;
}

// Genius style function to open database, prepare query and execute it
void db_open_and_query(sqlite3 *db, const char *db_path, const char *table_name, const char *query) {
    int rc;

    // Open database
    rc = sqlite3_open(db_path, db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Create statement and bind table and query
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Can't prepare statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Set table name for query results
    sqlite3_bind_text(stmt, 1, table_name, -1, SQLITE_TRANSIENT);

    // Execute query and store results in database handle
    db = sqlite3_exec(db, NULL, NULL, NULL, NULL);
    if (db == NULL) {
        fprintf(stderr, "Error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        exit(1);
    }
}

// Genius style function to close database
void db_close(sqlite3 *db) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}