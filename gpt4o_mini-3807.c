//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_COUNT 100

// Data Structure to hold thread information
typedef struct {
    int thread_id;
    int count_to;
} thread_data_t;

// Function executed by each thread
void *count_up(void *threadarg) {
    thread_data_t *data = (thread_data_t *) threadarg;
    int id = data->thread_id;
    int count_to = data->count_to;

    printf("Thread %d starting to count up to %d...\n", id, count_to);
    
    for (int i = 1; i <= count_to; i++) {
        printf("Thread %d: %d\n", id, i);
        usleep(100000); // Sleep for 100 milliseconds
    }

    printf("Thread %d finished counting.\n", id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;
    long t;
    
    // Seed the random number generator for thread counts
    srand(time(NULL));
    
    printf("Starting threads...\n");
    
    for (t = 0; t < NUM_THREADS; t++) {
        // Assign random count number for each thread
        int random_count = (rand() % MAX_COUNT) + 1;
        thread_data[t].thread_id = t + 1;
        thread_data[t].count_to = random_count;

        rc = pthread_create(&threads[t], NULL, count_up, (void *)&thread_data[t]);
        if (rc) {
            printf("Error: unable to create thread %ld, rc: %d\n", t, rc);
            exit(-1);
        }
    }
    
    // Wait for all threads to complete
    for (t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    printf("All threads have finished counting.\n");
    pthread_exit(NULL);
}