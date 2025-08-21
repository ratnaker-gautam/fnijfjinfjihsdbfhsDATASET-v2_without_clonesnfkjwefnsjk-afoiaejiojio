//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define WORK_TIME 3

typedef struct {
    int thread_id;
    int work_unit;
} thread_data_t;

void *perform_work(void *thread_arg) {
    thread_data_t *data = (thread_data_t *)thread_arg;
    printf("Thread %d starting work on unit %d...\n", data->thread_id, data->work_unit);

    // Simulating a workload with sleep
    sleep(WORK_TIME);
    
    printf("Thread %d finished working on unit %d.\n", data->thread_id, data->work_unit);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;
    
    printf("Starting asynchronous thread example...\n");
    
    // Create multiple threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].work_unit = i + 1; // Assigning unique work units
        rc = pthread_create(&threads[i], NULL, perform_work, (void *)&thread_data[i]);
        
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, rc: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Main thread work can happen here while worker threads are executing
    for (int i = 0; i < NUM_THREADS; i++) {
        // Demonstrate main thread doing something else, perhaps some logging
        printf("Main thread is waiting for thread %d to finish...\n", i);
        rc = pthread_join(threads[i], NULL);
        
        if (rc) {
            fprintf(stderr, "Error: Unable to join thread %d, rc: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }
    
    printf("All threads have completed work.\n");
    pthread_exit(NULL);
    
    return 0;
}