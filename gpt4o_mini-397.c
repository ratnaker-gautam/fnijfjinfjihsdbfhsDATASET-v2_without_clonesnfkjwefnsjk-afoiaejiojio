//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INCREMENT_COUNT 100000

typedef struct {
    int thread_id;
    long *counter;
} thread_data_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *increment_counter(void *thread_data) {
    thread_data_t *data = (thread_data_t *)thread_data;
    int thread_id = data->thread_id;
    long *counter = data->counter;
    
    for (int i = 0; i < INCREMENT_COUNT; i++) {
        pthread_mutex_lock(&mutex);
        (*counter)++;
        pthread_mutex_unlock(&mutex);
    }

    printf("Thread %d finished incrementing. Current value: %ld\n", thread_id, *counter);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    long global_counter = 0;

    // Creating threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].counter = &global_counter;

        int rc = pthread_create(&threads[i], NULL, increment_counter, (void *)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Joining threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final value of global counter: %ld\n", global_counter);
    
    // Clean up
    pthread_mutex_destroy(&mutex);
    pthread_exit(NULL);
}