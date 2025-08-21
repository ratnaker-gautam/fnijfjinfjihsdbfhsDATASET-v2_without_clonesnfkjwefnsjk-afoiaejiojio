//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the size of the shared array
#define ARRAY_SIZE 1024

// Define the shared array
uint64_t shared_array[ARRAY_SIZE];

// Define the mutex
pthread_mutex_t mutex;

// Define the thread function
void *thread_function(void *arg)
{
    // Get the thread ID
    int thread_id = *(int *)arg;

    // Perform bitwise operations on the shared array
    for (int i = thread_id; i < ARRAY_SIZE; i += NUM_THREADS)
    {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Perform bitwise AND operation
        shared_array[i] &= 0xAAAAAAAA;

        // Perform bitwise OR operation
        shared_array[i] |= 0x55555555;

        // Perform bitwise XOR operation
        shared_array[i] ^= 0xCCCCCCCC;

        // Perform bitwise NOT operation
        shared_array[i] = ~shared_array[i];

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    // Return NULL
    return NULL;
}

// Define the main function
int main()
{
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the shared array
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        shared_array[i] = i;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, thread_function, (void *)&i);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Print the shared array
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%lu\n", shared_array[i]);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Return 0
    return 0;
}