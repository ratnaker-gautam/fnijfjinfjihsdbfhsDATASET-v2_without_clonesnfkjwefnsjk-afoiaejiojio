//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

#define DB_NAME "example.db"
#define MAX_QUERY_LENGTH 256

// Function to execute a query and print results
int execute_query(sqlite3 *db, const char *query) {
    sqlite3_stmt *stmt;
    int rc;

    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    printf("Query: %s\n", query);
    printf("Results:\n");

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Assume we are querying a table with two columns: id (integer) and name (text)
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        printf("ID: %d, Name: %s\n", id, name);
    }

    sqlite3_finalize(stmt);
    return SQLITE_OK;
}

// Function to create a sample database and table
int create_database_and_table() {
    sqlite3 *db;
    char *errMsg = 0;

    int rc = sqlite3_open(DB_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    const char *sql_create_table =
        "CREATE TABLE IF NOT EXISTS Users ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "Name TEXT NOT NULL);";

    rc = sqlite3_exec(db, sql_create_table, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);
    return SQLITE_OK;
}

// Function to insert sample data into the table
int insert_sample_data() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    const char *sql_insert = "INSERT INTO Users (Name) VALUES (?);";
    char *errMsg = 0;

    int rc = sqlite3_open(DB_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    rc = sqlite3_prepare_v2(db, sql_insert, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return rc;
    }

    const char *names[] = {"Alice", "Bob", "Charlie", "David", "Eva"};
    for (int i = 0; i < 5; i++) {
        sqlite3_bind_text(stmt, 1, names[i], -1, SQLITE_STATIC);
        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        }
        sqlite3_reset(stmt);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return SQLITE_OK;
}

// Main function
int main(void) {
    if (create_database_and_table() != SQLITE_OK) {
        fprintf(stderr, "Failed to create table.\n");
        return EXIT_FAILURE;
    }

    if (insert_sample_data() != SQLITE_OK) {
        fprintf(stderr, "Failed to insert sample data.\n");
        return EXIT_FAILURE;
    }

    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    const char *query = "SELECT * FROM Users;";
    if (execute_query(db, query) != SQLITE_OK) {
        fprintf(stderr, "Error executing query.\n");
    }

    sqlite3_close(db);
    return EXIT_SUCCESS;
}