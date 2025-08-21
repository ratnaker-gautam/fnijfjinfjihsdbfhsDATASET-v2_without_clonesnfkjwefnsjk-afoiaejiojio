//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024*1024

void *thread_function(void *param);

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    void *status;

    /* Initialize random seed */
    srand(time(NULL));

    /* Create NUM_THREADS threads, each with its own random priority */
    for (i = 0; i < NUM_THREADS; i++) {
        int priority = rand() % 10; // Random priority between 0 and 9
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)priority);
        if (rc) {
            printf("Error creating thread: %d\n", rc);
            exit(1);
        }
    }

    /* Wait for all threads to finish */
    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error joining thread: %d\n", rc);
            exit(1);
        }
    }

    printf("All threads have finished.\n");

    return 0;
}

void *thread_function(void *param) {
    int priority = (int)param;
    int i;

    /* Simulate some work */
    for (i = 0; i < 1000000; i++) {
        int j = rand() % 1000000;
    }

    /* Print thread ID and priority */
    printf("Thread %lu finished with priority %d\n", (unsigned long)pthread_self(), priority);

    return NULL;
}