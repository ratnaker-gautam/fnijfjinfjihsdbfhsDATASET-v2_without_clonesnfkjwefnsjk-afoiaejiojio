//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 10
// Define the stack size for each thread
#define STACK_SIZE 1024

// Function to be executed by each thread
void* happy_thread(void* arg)
{
    int thread_id = *(int*) arg;
    printf("Hello, world! I am thread %d and I am happy to be alive!\n", thread_id);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    int rc;

    // Initialize thread IDs
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        rc = pthread_create(&threads[i], NULL, happy_thread, (void*) &thread_ids[i]);
        if (rc)
        {
            printf("Error: unable to create thread %d, %s\n", i, strerror(rc));
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        rc = pthread_join(threads[i], NULL);
        if (rc)
        {
            printf("Error: unable to join thread %d, %s\n", i, strerror(rc));
            exit(EXIT_FAILURE);
        }
    }

    printf("All threads have finished executing. Goodbye!\n");
    return 0;
}