//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the structure for passing data to threads
struct thread_data {
    int thread_id;
    int sum;
};

// Function to be executed by each thread
void *sum_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i, sum = 0;

    // Calculate the sum of numbers from 1 to 1000
    for (i = 1; i <= 1000; i++) {
        sum += i;
    }

    // Store the result in the shared data structure
    data->sum = sum;

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, rc, sum = 0;

    // Initialize random seeds
    srand(time(NULL));

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].sum = 0;

        rc = pthread_create(&threads[i], NULL, sum_thread, (void *) &data[i]);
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

        // Add the result from each thread
        sum += data[i].sum;
    }

    // Print the final result
    printf("Sum of numbers from 1 to 1000: %d\n", sum);

    return 0;
}