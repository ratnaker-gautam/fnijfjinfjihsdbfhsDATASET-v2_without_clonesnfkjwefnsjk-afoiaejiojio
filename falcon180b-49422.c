//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_VALUE 1000000000

int values[NUM_THREADS];
int next_value = 1;
int finished_threads = 0;

void *runner(void *param) {
    int thread_id = (int) param;
    int value = next_value;
    next_value++;

    for (int i = 0; i < MAX_VALUE; i++) {
        if (value % 2 == 0) {
            value++;
        } else {
            printf("Thread %d printed %d\n", thread_id, value);
            finished_threads++;
            if (finished_threads == NUM_THREADS) {
                exit(0);
            }
            value++;
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, runner, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}