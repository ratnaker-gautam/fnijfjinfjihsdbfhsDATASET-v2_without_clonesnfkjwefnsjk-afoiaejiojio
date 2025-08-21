//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

pthread_mutex_t mutex_sum;
int global_sum = 0;

typedef struct {
    int thread_id;
    int max_value;
} ThreadData;

void* calculate_sum(void* threadarg) {
    ThreadData* data = (ThreadData*) threadarg;
    int thread_id = data->thread_id;
    int max_value = data->max_value;
    int local_sum = 0;

    // Calculating the sum of numbers from 1 to max_value
    for(int i = 1; i <= max_value; i++) {
        local_sum += i;
    }

    // Locking mutex to protect global sum modification
    pthread_mutex_lock(&mutex_sum);
    
    printf("Thread %d: local_sum = %d\n", thread_id, local_sum);
    global_sum += local_sum;
    
    pthread_mutex_unlock(&mutex_sum);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;
    long t;
    
    pthread_mutex_init(&mutex_sum, NULL);

    // Creating threads
    for(t = 0; t < NUM_THREADS; t++) {
        thread_data[t].thread_id = t + 1;
        thread_data[t].max_value = (t + 1) * 10; // Each thread sums numbers 1 to (t+1)*10
        
        rc = pthread_create(&threads[t], NULL, calculate_sum, (void*)&thread_data[t]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %ld, rc: %d\n", t, rc);
            exit(-1);
        }
    }

    // Waiting for all threads to finish
    for(t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    printf("Global sum of all threads = %d\n", global_sum);
    
    // Cleaning up the mutex
    pthread_mutex_destroy(&mutex_sum);
    
    pthread_exit(NULL);
}