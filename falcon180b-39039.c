//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the thread data structure
typedef struct {
    int id;
    void *result;
} thread_data_t;

// Define the thread function
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d started...\n", data->id);
    sleep(1); // Simulate some work
    printf("Thread %d finished.\n", data->id);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i, rc;

    // Initialize the thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].result = NULL;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], &data[i].result);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have finished.\n");
    return 0;
}