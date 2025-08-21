//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

typedef struct {
    int thread_id;
    int count_to;
} ThreadData;

// Function to be executed by each thread
void* count_numbers(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int id = data->thread_id;
    int count_to = data->count_to;

    printf("Thread %d starting...\n", id);
    for (int i = 1; i <= count_to; i++) {
        printf("Thread %d counting: %d\n", id, i);
        sleep(1);  // Simulating some work with sleep
    }
    printf("Thread %d finished counting.\n", id);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;
    int count_to = MAX_COUNT;

    // Create and start threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].count_to = count_to;

        printf("Creating thread %d...\n", thread_data[i].thread_id);
        rc = pthread_create(&threads[i], NULL, count_numbers, (void*)&thread_data[i]);

        if (rc) {
            fprintf(stderr, "Error: unable to create thread %d, code: %d\n", i + 1, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished execution.\n");
    pthread_exit(NULL);
}