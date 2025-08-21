//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

pthread_mutex_t mutex;

void* thread_function(void* thread_id) {
    long tid = (long)thread_id;
    int sleep_time;
    
    for (int count = 1; count <= MAX_COUNT; count++) {
        sleep_time = rand() % 3 + 1; // sleep between 1 to 3 seconds
        sleep(sleep_time);
        
        pthread_mutex_lock(&mutex);
        printf("Thread %ld is incrementing count to %d after sleeping for %d seconds.\n", tid, count, sleep_time);
        pthread_mutex_unlock(&mutex);
    }
    
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);
    
    printf("Creating %d threads...\n", NUM_THREADS);
    
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_function, (void*)i) != 0) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed. Cleaning up...\n");
    pthread_mutex_destroy(&mutex);
    return 0;
}