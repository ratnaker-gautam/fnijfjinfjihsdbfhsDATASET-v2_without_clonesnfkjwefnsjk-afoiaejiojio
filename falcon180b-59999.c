//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the stack size for each thread
#define STACK_SIZE 1024 * 1024

// Define the function to be executed by each thread
void *sum_array(void *arg) {
    int *array = (int *) arg;
    int sum = 0;
    for (int i = 0; i < 100000000; i++) {
        sum += array[i];
    }
    return (void *) sum;
}

// Define the main function
int main() {
    // Initialize the array to be summed
    int array[100000000];
    for (int i = 0; i < 100000000; i++) {
        array[i] = i;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, sum_array, &array);
        if (rc) {
            printf("Failed to create thread %d\n", i);
            exit(1);
        }
    }

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        void *result;
        int rc = pthread_join(threads[i], &result);
        if (rc) {
            printf("Failed to join thread %d\n", i);
            exit(1);
        }
        printf("Thread %d returned %d\n", i, (int) result);
    }

    return 0;
}