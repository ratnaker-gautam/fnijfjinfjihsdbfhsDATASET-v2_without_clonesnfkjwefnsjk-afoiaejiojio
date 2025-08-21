//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Define the database schema
typedef struct {
    int id;
    char *name;
    int age;
} person;

// Create a new database
int create_database(const char *filename) {
    sqlite3 *db;
    int rc;

    // Open the database
    rc = sqlite3_open(filename, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Create the table
    rc = sqlite3_exec(db, "CREATE TABLE people (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)", NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Close the database
    sqlite3_close(db);
    return 0;
}

// Insert a new record into the database
int insert_record(const char *filename, person *p) {
    sqlite3 *db;
    int rc;
    sqlite3_stmt *stmt;

    // Open the database
    rc = sqlite3_open(filename, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the statement
    rc = sqlite3_prepare_v2(db, "INSERT INTO people (name, age) VALUES (?, ?)", -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Bind the parameters
    rc = sqlite3_bind_text(stmt, 1, p->name, -1, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding name: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    rc = sqlite3_bind_int(stmt, 2, p->age);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding age: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);
    return 0;
}

// Query the database
int query_database(const char *filename, const char *query) {
    sqlite3 *db;
    int rc;
    sqlite3_stmt *stmt;
    int row_count = 0;

    // Open the database
    rc = sqlite3_open(filename, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the statement
    rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Execute the statement
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Get the data from the row
        int id = sqlite3_column_int(stmt, 0);
        char *name = (char *)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);

        // Print the data
        printf("%d %s %d\n", id, name, age);
        row_count++;
    }

    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Close the database
    sqlite3_close(db);
    return row_count;
}

int main() {
    // Create a new database
    create_database("people.db");

    // Insert some records into the database
    person p1 = {1, "John Smith", 30};
    insert_record("people.db", &p1);

    person p2 = {2, "Jane Doe", 25};
    insert_record("people.db", &p2);

    // Query the database
    query_database("people.db", "SELECT * FROM people");

    return 0;
}