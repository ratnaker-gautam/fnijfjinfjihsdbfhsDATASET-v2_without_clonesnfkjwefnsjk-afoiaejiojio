//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads that can be created
#define MAX_THREADS 10

// Define the structure for passing data to threads
typedef struct {
    int thread_id;
    int sum;
} thread_data_t;

// Function to be executed by each thread
void *sum_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    int sum = 0;

    // Calculate the sum of numbers from 1 to n
    for (i = 1; i <= data->thread_id; i++) {
        sum += i;
    }

    // Store the sum in the shared data structure
    data->sum = sum;

    pthread_exit(0);
}

// Main function
int main() {
    int i, rc;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    // Initialize the shared data structure
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].sum = 0;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, sum_thread, (void *) &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join with the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    // Print the results
    printf("Thread ID | Sum\n");
    for (i = 0; i < MAX_THREADS; i++) {
        printf("%d | %d\n", data[i].thread_id, data[i].sum);
    }

    return 0;
}