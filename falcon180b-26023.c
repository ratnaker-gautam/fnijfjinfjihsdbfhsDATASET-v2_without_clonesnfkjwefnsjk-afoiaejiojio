//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DATA_SIZE 1000000 // Maximum size of data
#define MAX_THREADS 8 // Maximum number of threads
#define THREAD_STACK_SIZE 8192 // Stack size for each thread

// Data to be processed by threads
int data[MAX_DATA_SIZE];

// Function to be executed by each thread
void process_data(void *param) {
    int start, end, thread_id;
    pthread_t thread_id_p;

    // Get thread id
    thread_id = *(int*)param;

    // Get start and end indices for this thread
    start = thread_id * (MAX_DATA_SIZE / MAX_THREADS);
    end = (thread_id + 1) * (MAX_DATA_SIZE / MAX_THREADS) - 1;

    // Process data in the given range
    for (int i = start; i <= end; i++) {
        data[i] += data[i] * data[i];
    }

    // Print thread id and processed data range
    printf("Thread %d processed data from index %d to %d\n", thread_id, start, end);

    // Exit thread
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int rc;
    int i;

    // Initialize random data
    for (i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = rand() % 100;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        rc = pthread_create(&threads[i], NULL, process_data, &thread_ids[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}