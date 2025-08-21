//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#include <pthread.h>

// Mutex to protect the database connection
pthread_mutex_t db_mutex = PTHREAD_MUTEX_INITIALIZER;

// Database connection
sqlite3 *db;

// Query string
const char *query = "SELECT * FROM users WHERE username = ? AND password = ?";

// Query parameters
const char *username = "admin";
const char *password = "password";

// Query result
sqlite3_stmt *stmt;

// Main function
int main() {
    // Open the database connection
    if (sqlite3_open("users.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening the database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Prepare the query
    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing the query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Bind the query parameters
    if (sqlite3_bind_text(stmt, 1, username, -1, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error binding the username parameter: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    if (sqlite3_bind_text(stmt, 2, password, -1, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error binding the password parameter: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Execute the query
    int rc = sqlite3_step(stmt);

    // Check the query result
    if (rc == SQLITE_ROW) {
        // The user was found
        printf("User found: %s\n", username);
    } else if (rc == SQLITE_DONE) {
        // The user was not found
        printf("User not found\n");
    } else {
        // An error occurred
        fprintf(stderr, "Error executing the query: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Finalize the query
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}