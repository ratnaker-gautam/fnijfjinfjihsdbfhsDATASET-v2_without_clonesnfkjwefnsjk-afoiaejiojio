//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 5

// Structure to hold data for each thread
typedef struct {
    int thread_id;
    int num_rows;
} ThreadData;

// Function to print a pattern
void* printPattern(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int id = data->thread_id;
    int rows = data->num_rows;
    int i, j;

    // Generate the pattern based on the thread ID
    for (i = 1; i <= rows; ++i) {
        // Print leading spaces for formatting
        for (j = 0; j < rows - i; ++j) {
            printf(" ");
        }
        // Print pattern numbers
        for (j = 1; j <= i; ++j) {
            printf("%d ", j);
        }
        // Print sequential number based on thread ID
        printf("(%d)", id);
        printf("\n");
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    int rows_per_thread = 5; // Number of rows to be printed by each thread
    int rc, i;

    printf("Multi-threaded Pattern Printing\n");
    printf("Total Threads: %d, Rows per Thread: %d\n\n", MAX_THREADS, rows_per_thread);

    // Create threads
    for (i = 0; i < MAX_THREADS; ++i) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].num_rows = rows_per_thread;

        rc = pthread_create(&threads[i], NULL, printPattern, (void*)&thread_data[i]);
        if (rc) {
            printf("Error creating thread %d: %d\n", i + 1, rc);
            exit(-1);
        }
    }

    // Wait for all threads to complete
    for (i = 0; i < MAX_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("\nPattern printing completed.\n");
    return 0;
}