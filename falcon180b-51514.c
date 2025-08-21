//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Struct to hold data for each thread
typedef struct {
    int id;
    int sum;
} thread_data_t;

// Function to be executed by each thread
void *sum_thread(void *arg) {
    int i;
    thread_data_t *data = (thread_data_t *) arg;

    // Calculate sum for this thread
    for (i = 0; i < 100000; i++) {
        data->sum += i;
    }

    printf("Thread %d finished with sum %d\n", data->id, data->sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i, rc;

    // Initialize data for each thread
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].sum = 0;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, sum_thread, &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}