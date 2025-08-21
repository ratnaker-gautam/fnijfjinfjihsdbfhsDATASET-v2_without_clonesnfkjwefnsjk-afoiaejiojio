//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define THREAD_NUM 4
#define ITERATIONS 10000000

int shared_array[MAX_SIZE];
int thread_results[THREAD_NUM];

void *runner(void *param);

int main() {
    int i;
    pthread_t threads[THREAD_NUM];
    srand(time(NULL));

    // Initialize the shared array
    for (i = 0; i < MAX_SIZE; i++) {
        shared_array[i] = rand() % 10;
    }

    // Create threads
    for (i = 0; i < THREAD_NUM; i++) {
        pthread_create(&threads[i], NULL, runner, (void *)i);
    }

    // Join threads
    for (i = 0; i < THREAD_NUM; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    for (i = 0; i < THREAD_NUM; i++) {
        printf("Thread %d result: %d\n", i, thread_results[i]);
    }

    return 0;
}

void *runner(void *param) {
    int thread_id = (int)param;
    int sum = 0;

    for (int i = 0; i < ITERATIONS; i++) {
        sum += shared_array[thread_id * MAX_SIZE / THREAD_NUM + i % MAX_SIZE];
    }

    thread_results[thread_id] = sum;

    return NULL;
}