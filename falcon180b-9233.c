//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Array to store thread IDs
pthread_t threads[MAX_THREADS];

// Function to be executed by each thread
void *sum_even_integers(void *param) {
    int start = *(int *) param;
    int end = start + 1000;
    int sum = 0;

    // Calculate sum of even integers in the given range
    for (int i = start; i <= end; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }

    // Print the result
    printf("Thread %lu calculated sum of even integers from %d to %d: %d\n",
           (unsigned long) pthread_self(), start, end, sum);

    return NULL;
}

int main() {
    int num_threads = 5;
    int thread_id;
    int start_range, end_range;

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        start_range = rand() % 1000;
        end_range = start_range + 1000;
        thread_id = i + 1; // Thread ID starts from 1

        // Create thread and pass parameters
        if (pthread_create(&threads[i], NULL, sum_even_integers,
                            (void *) &start_range)!= 0) {
            printf("Error: Unable to create thread %d\n", thread_id);
            exit(1);
        }
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error: Unable to join thread %d\n", i + 1);
            exit(1);
        }
    }

    return 0;
}