//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sqlite3.h>

#define NUM_THREADS 4

// Mutex to protect access to the database connection
pthread_mutex_t db_mutex = PTHREAD_MUTEX_INITIALIZER;

// Database connection
sqlite3 *db;

// Function to execute a query
void *execute_query(void *arg) {
    // Get the query from the argument
    char *query = (char *)arg;

    // Lock the database connection
    pthread_mutex_lock(&db_mutex);

    // Prepare the query
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Error preparing query: %s\n", sqlite3_errmsg(db));
        pthread_mutex_unlock(&db_mutex);
        return NULL;
    }

    // Execute the query
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Print the results
        printf("%s\n", sqlite3_column_text(stmt, 0));
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Unlock the database connection
    pthread_mutex_unlock(&db_mutex);

    return NULL;
}

int main() {
    // Open the database
    if (sqlite3_open("database.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Create threads to execute queries
    pthread_t threads[NUM_THREADS];
    char *queries[] = {
        "SELECT * FROM table1",
        "SELECT * FROM table2",
        "SELECT * FROM table3",
        "SELECT * FROM table4",
    };

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, execute_query, queries[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return EXIT_FAILURE;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread\n");
            return EXIT_FAILURE;
        }
    }

    // Close the database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}