//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 5

// Define the stack size for each thread
#define STACK_SIZE (1024 * 1024)

void *thread_func(void *arg);

int main()
{
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    // Initialize the thread IDs
    for (i = 0; i < NUM_THREADS; i++)
    {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *)i);
        if (rc)
        {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join with each thread
    for (i = 0; i < NUM_THREADS; i++)
    {
        rc = pthread_join(threads[i], NULL);
        if (rc)
        {
            printf("Error: Unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Main thread exiting...\n");
    return 0;
}

void *thread_func(void *arg)
{
    int thread_id = (int)arg;

    printf("Thread %d started...\n", thread_id);

    // Sleep for a random amount of time
    sleep(rand() % 5);

    printf("Thread %d exiting...\n", thread_id);
    return NULL;
}