//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

typedef struct {
    int id;
    char *name;
    int age;
} person;

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    char *db_file = "database.db";
    char *sql = "SELECT * FROM people WHERE name = ? AND age = ?";
    int rc;

    // Open the database
    rc = sqlite3_open(db_file, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Prepare the statement
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Bind the parameters
    rc = sqlite3_bind_text(stmt, 1, "John", -1, SQLITE_STATIC);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    rc = sqlite3_bind_int(stmt, 2, 30);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Step through the results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        person p;
        p.id = sqlite3_column_int(stmt, 0);
        p.name = (char *)sqlite3_column_text(stmt, 1);
        p.age = sqlite3_column_int(stmt, 2);

        printf("ID: %d, Name: %s, Age: %d\n", p.id, p.name, p.age);
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}