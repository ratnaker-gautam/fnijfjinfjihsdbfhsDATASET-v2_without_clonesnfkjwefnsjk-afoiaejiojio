//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

int shared_data[NUM_THREADS];
int thread_data[NUM_THREADS];

void init_shared_data() {
    for (int i = 0; i < NUM_THREADS; i++) {
        shared_data[i] = i;
    }
}

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        int sum = 0;
        for (int j = 0; j < NUM_THREADS; j++) {
            sum += shared_data[j];
        }
        thread_data[thread_id] = sum;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;

    srand(time(NULL));

    init_shared_data();

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Thread data:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d data: %d\n", i, thread_data[i]);
    }

    return 0;
}