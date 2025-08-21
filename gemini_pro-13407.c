//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sqlite3.h>

// Database structure
typedef struct {
    sqlite3 *db;
    char *sql;
    sqlite3_stmt *stmt;
    int rc;
} db_t;

// Initialize the database
db_t init_db(char *path) {
    db_t db;
    db.rc = sqlite3_open(path, &db.db);
    if (db.rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db.db));
        exit(EXIT_FAILURE);
    }
    return db;
}

// Prepare a statement
db_t prepare_stmt(db_t db, char *sql) {
    db.rc = sqlite3_prepare(db.db, sql, -1, &db.stmt, NULL);
    if (db.rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db.db));
        exit(EXIT_FAILURE);
    }
    return db;
}

// Execute a statement
db_t exec_stmt(db_t db) {
    db.rc = sqlite3_step(db.stmt);
    if (db.rc != SQLITE_ROW && db.rc != SQLITE_DONE) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db.db));
        exit(EXIT_FAILURE);
    }
    return db;
}

// Finalize a statement
db_t finalize_stmt(db_t db) {
    db.rc = sqlite3_finalize(db.stmt);
    if (db.rc != SQLITE_OK) {
        fprintf(stderr, "Error finalizing statement: %s\n", sqlite3_errmsg(db.db));
        exit(EXIT_FAILURE);
    }
    return db;
}

// Close the database
void close_db(db_t db) {
    sqlite3_close(db.db);
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <database path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Initialize the database
    db_t db = init_db(argv[1]);

    // Prepare a statement
    db = prepare_stmt(db, "SELECT * FROM users");

    // Execute the statement
    while ((db = exec_stmt(db)).rc == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(db.stmt, 0);
        char *name = (char *) sqlite3_column_text(db.stmt, 1);

        // Print the results
        printf("%d %s\n", id, name);
    }

    // Finalize the statement
    db = finalize_stmt(db);

    // Close the database
    close_db(db);

    return EXIT_SUCCESS;
}