//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define NUM_THREADS 4
#define QUERY_COUNT 1000

typedef struct {
    sqlite3 *db;
    char *query;
    int id;
} thread_data_t;

static void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    sqlite3_stmt *stmt;
    int rc;

    // Prepare the statement.
    rc = sqlite3_prepare_v2(data->db, data->query, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "sqlite3_prepare_v2 failed: %s\n", sqlite3_errmsg(data->db));
        return NULL;
    }

    // Execute the query.
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Process the row.
    }

    // Finalize the statement.
    sqlite3_finalize(stmt);

    return NULL;
}

int main(int argc, char *argv[]) {
    sqlite3 *db;
    int rc;
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;

    // Open the database.
    rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "sqlite3_open failed: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    // Create the threads.
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].db = db;
        data[i].query = sqlite3_mprintf("SELECT * FROM test WHERE id = %d", i);
        data[i].id = i;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join the threads.
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the database.
    sqlite3_close(db);

    return 0;
}