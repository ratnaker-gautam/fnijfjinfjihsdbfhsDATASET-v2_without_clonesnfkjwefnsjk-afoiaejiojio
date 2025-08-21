//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to be executed by threads
void* thread_func(void* arg)
{
    int* count = (int*)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the counter
    (*count)++;

    // Sleep for a random amount of time
    usleep(rand() % 100000);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main()
{
    // Create array of threads
    pthread_t threads[NUM_THREADS];

    // Create array to store count for each thread
    int counts[NUM_THREADS];

    // Initialize counts to zero
    for (int i = 0; i < NUM_THREADS; i++)
    {
        counts[i] = 0;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, thread_func, &counts[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Print the count for each thread
    for (int i = 0; i < NUM_THREADS; i++)
    {
        printf("Thread %d: %d\n", i, counts[i]);
    }

    return 0;
}