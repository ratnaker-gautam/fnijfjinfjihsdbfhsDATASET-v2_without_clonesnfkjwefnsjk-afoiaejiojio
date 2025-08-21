//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the Fibonacci sequence limit
#define FIB_LIMIT 100

// Define the mutex
pthread_mutex_t mutex;

// Define the shared variables
int fib_sequence[FIB_LIMIT];
int next_index = 0;

// Define the thread function
void *generate_fibonacci(void *arg) {
    // Get the thread ID
    int thread_id = (int)arg;

    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&mutex);

        // Check if the next index is within the limit
        if (next_index >= FIB_LIMIT) {
            // Release the mutex
            pthread_mutex_unlock(&mutex);

            // Exit the thread
            pthread_exit(NULL);
        }

        // Calculate the next Fibonacci number
        int next_fib = 0;
        if (next_index == 0) {
            next_fib = 0;
        } else if (next_index == 1) {
            next_fib = 1;
        } else {
            next_fib = fib_sequence[next_index - 1] + fib_sequence[next_index - 2];
        }

        // Store the next Fibonacci number in the sequence
        fib_sequence[next_index] = next_fib;

        // Increment the next index
        next_index++;

        // Release the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        usleep(rand() % 100000);
    }

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_fibonacci, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the Fibonacci sequence
    printf("Fibonacci sequence: ");
    for (int i = 0; i < FIB_LIMIT; i++) {
        printf("%d ", fib_sequence[i]);
    }
    printf("\n");

    return 0;
}