//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define COUNTS_PER_THREAD 10

// Struct to hold thread data
typedef struct {
    int thread_id;
    int count;
} ThreadData;

// Thread function that performs counting
void* count_numbers(void* threadarg) {
    ThreadData* data = (ThreadData*)threadarg;
    int thread_id = data->thread_id;
    int count = data->count;

    for (int i = 0; i < count; i++) {
        printf("Thread %d counting: %d\n", thread_id, i + 1);
        usleep(100000); // Mimic work
    }

    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].count = COUNTS_PER_THREAD;
        printf("Creating thread %d\n", thread_data[i].thread_id);
        
        rc = pthread_create(&threads[i], NULL, count_numbers, (void*)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, return code: %d\n", i + 1, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed successfully!\n");
    pthread_exit(NULL);
}