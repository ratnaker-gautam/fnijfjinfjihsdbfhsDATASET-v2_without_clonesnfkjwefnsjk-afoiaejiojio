//Falcon-180B DATASET v1.0 Category: Educational ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

int shared_data = 0;

void *thread_function(void *threadid) {
    int tid = *(int *) threadid;
    int i;

    for (i = 0; i < 10; i++) {
        printf("Thread %d is incrementing shared data...\n", tid);
        shared_data++;
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    void *status;

    printf("Starting threads...\n");

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
        printf("Thread %d has been created\n", i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
        printf("Thread %d has exited\n", i);
    }

    printf("Shared data: %d\n", shared_data);

    return 0;
}