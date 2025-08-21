//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// Function to execute SQL query and fetch results
int executeQuery(const char *query) {
    int rc;
    sqlite3 *db;
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    rc = sqlite3_exec(db, query, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    sqlite3_close(db);
    return 0;
}

// Function to print query results
void printResults(sqlite3_context *ctx) {
    int rc;
    while ((rc = sqlite3_step(ctx)) == SQLITE_ROW) {
        printf("%s\t%s\n", sqlite3_column_text(ctx, 0), sqlite3_column_text(ctx, 1));
    }
    if (rc!= SQLITE_DONE) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(ctx));
    }
}

// Function to insert a new row into the table
int insertRow(const char *query) {
    int rc;
    sqlite3 *db;
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    rc = sqlite3_exec(db, query, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    sqlite3_close(db);
    return 0;
}

// Function to update an existing row in the table
int updateRow(const char *query) {
    int rc;
    sqlite3 *db;
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    rc = sqlite3_exec(db, query, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    sqlite3_close(db);
    return 0;
}

// Function to delete a row from the table
int deleteRow(const char *query) {
    int rc;
    sqlite3 *db;
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    rc = sqlite3_exec(db, query, 0, 0, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    sqlite3_close(db);
    return 0;
}

int main() {
    // Open the database
    sqlite3 *db;
    int rc;
    rc = sqlite3_open("example.db", &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Create a table if it doesn't exist
    char *createTableQuery = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)";
    rc = executeQuery(createTableQuery);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Insert some data into the table
    char *insertQuery = "INSERT INTO users (name, age) VALUES ('John Doe', 25)";
    rc = insertRow(insertQuery);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Query the table and print the results
    char *selectQuery = "SELECT * FROM users";
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, selectQuery, -1, &stmt, 0);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }
    printResults(stmt);
    rc = sqlite3_finalize(stmt);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Update an existing row in the table
    char *updateQuery = "UPDATE users SET age=30 WHERE name='John Doe'";
    rc = updateRow(updateQuery);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Delete a row from the table
    char *deleteQuery = "DELETE FROM users WHERE name='John Doe'";
    rc = deleteRow(deleteQuery);
    if (rc) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    // Close the database
    sqlite3_close(db);

    return 0;
}