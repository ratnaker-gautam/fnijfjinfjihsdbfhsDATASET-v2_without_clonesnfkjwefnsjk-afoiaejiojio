//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <sqlite3.h>

// Define the database file
#define DB_FILE "database.sqlite"

// Define the maximum number of threads
#define MAX_THREADS 4

// Define the thread data
typedef struct {
    sqlite3 *db;
    char *sql;
} thread_data_t;

// Define the mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function
void *thread_function(void *arg) {
    // Get the thread data
    thread_data_t *data = (thread_data_t *)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Prepare the statement
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(data->db, data->sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(data->db));
        return NULL;
    }

    // Step through the results
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Get the column values
        int id = sqlite3_column_int(stmt, 0);
        char *name = (char *)sqlite3_column_text(stmt, 1);

        // Print the results
        printf("ID: %d, Name: %s\n", id, name);
    }

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Return NULL
    return NULL;
}

// Main function
int main(int argc, char *argv[]) {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open(DB_FILE, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to open database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Create the thread data
    thread_data_t data[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].db = db;
        data[i].sql = "SELECT * FROM people";
    }

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the database
    sqlite3_close(db);

    // Return success
    return EXIT_SUCCESS;
}