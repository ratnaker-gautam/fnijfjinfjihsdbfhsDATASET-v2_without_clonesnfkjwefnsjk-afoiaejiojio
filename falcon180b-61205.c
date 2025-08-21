//Falcon-180B DATASET v1.0 Category: Data mining ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_VALUE 10000

int data[MAX_VALUE];
int results[NUM_THREADS];

void *runner(void *param);

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_VALUE; i++) {
        data[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    int thread_id;
    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_create(&threads[thread_id], NULL, runner, (void *)thread_id);
    }

    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_join(threads[thread_id], NULL);
    }

    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        printf("Thread %d found %d results.\n", thread_id, results[thread_id]);
    }

    return 0;
}

void *runner(void *param) {
    int thread_id = (int)param;
    int i, j, count = 0;

    for (i = thread_id * MAX_VALUE / NUM_THREADS; i < (thread_id + 1) * MAX_VALUE / NUM_THREADS && count < 10; i++) {
        if (data[i] % 2 == 0) {
            results[thread_id]++;
            count++;
        }
    }

    return NULL;
}