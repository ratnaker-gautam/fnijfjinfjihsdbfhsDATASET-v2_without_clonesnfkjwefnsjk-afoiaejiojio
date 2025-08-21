//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

typedef struct {
    int thread_id;
    int work_load;
} thread_data_t;

void* perform_work(void* threadarg) {
    thread_data_t* data = (thread_data_t*) threadarg;
    int thread_id = data->thread_id;
    int work_load = data->work_load;

    printf("Thread %d: Starting with a work load of %d...\n", thread_id, work_load);
    for (int i = 0; i < work_load; i++) {
        printf("Thread %d: Working... %d\n", thread_id, i + 1);
        sleep(1); // Simulate some work being done with a sleep
    }
    printf("Thread %d: Completed work.\n", thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;
    long t;

    printf("Creating %d threads...\n", NUM_THREADS);
    for (t = 0; t < NUM_THREADS; t++) {
        thread_data[t].thread_id = t;
        thread_data[t].work_load = rand() % 5 + 1; // Assign a random workload between 1 to 5
        rc = pthread_create(&threads[t], NULL, perform_work, (void*)&thread_data[t]);
        if (rc) {
            printf("Error: unable to create thread %ld, return code: %d\n", t, rc);
            exit(-1);
        }
    }

    // Wait for all threads to finish
    for (t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    printf("All threads completed successfully.\n");
    pthread_exit(NULL);
}