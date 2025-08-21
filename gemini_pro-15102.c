//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sqlite3.h>

// Shared data structure
typedef struct {
    sqlite3 *db;
    pthread_mutex_t mutex;
} db_context;

// Thread function
void *thread_func(void *arg) {
    db_context *ctx = (db_context *)arg;
    char *sql = "SELECT * FROM table WHERE id = ?";
    sqlite3_stmt *stmt;
    int rc;

    // Acquire the database lock
    pthread_mutex_lock(&ctx->mutex);

    // Prepare the statement
    rc = sqlite3_prepare_v2(ctx->db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(ctx->db));
        return NULL;
    }

    // Bind the parameter
    rc = sqlite3_bind_int(stmt, 1, 1);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error binding parameter: %s\n", sqlite3_errmsg(ctx->db));
        sqlite3_finalize(stmt);
        return NULL;
    }

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(ctx->db));
        sqlite3_finalize(stmt);
        return NULL;
    }

    // Get the result
    int id = sqlite3_column_int(stmt, 0);
    const char *name = (const char *)sqlite3_column_text(stmt, 1);

    // Print the result
    printf("ID: %d, Name: %s\n", id, name);

    // Finalize the statement
    sqlite3_finalize(stmt);

    // Release the database lock
    pthread_mutex_unlock(&ctx->mutex);

    return NULL;
}

int main() {
    // Open the database
    sqlite3 *db;
    int rc = sqlite3_open("database.sqlite", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return EXIT_FAILURE;
    }

    // Initialize the shared data structure
    db_context ctx;
    ctx.db = db;
    pthread_mutex_init(&ctx.mutex, NULL);

    // Create threads
    pthread_t threads[4];
    for (int i = 0; i < 4; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, &ctx);
        if (rc != 0) {
            fprintf(stderr, "Error creating thread: %s\n", strerror(rc));
            sqlite3_close(db);
            return EXIT_FAILURE;
        }
    }

    // Join threads
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the shared data structure
    pthread_mutex_destroy(&ctx.mutex);

    // Close the database
    sqlite3_close(db);

    return EXIT_SUCCESS;
}