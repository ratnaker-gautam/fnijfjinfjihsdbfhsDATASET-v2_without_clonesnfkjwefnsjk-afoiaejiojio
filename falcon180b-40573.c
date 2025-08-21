//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <limits.h>

#define SIZE 1000000
#define NUM_THREADS 4
#define MAX_ITERATIONS 100000

int data[SIZE];
int num_iterations = 0;
int num_threads = 0;
int *thread_data[NUM_THREADS];
pthread_t threads[NUM_THREADS];
pthread_mutex_t lock;

void *thread_func(void *arg) {
    int thread_num = *(int *) arg;
    int start = thread_num * (SIZE / NUM_THREADS);
    int end = (thread_num + 1) * (SIZE / NUM_THREADS) - 1;
    int i;

    for (i = start; i <= end; i++) {
        pthread_mutex_lock(&lock);
        num_iterations++;
        pthread_mutex_unlock(&lock);

        int j;
        for (j = 0; j < MAX_ITERATIONS; j++) {
            data[i] += j;
        }
    }

    return NULL;
}

int main() {
    int i;
    for (i = 0; i < SIZE; i++) {
        data[i] = i;
    }

    pthread_mutex_init(&lock, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i] = malloc(sizeof(int) * (SIZE / NUM_THREADS));
        memcpy(thread_data[i], &data[i * (SIZE / NUM_THREADS)], sizeof(int) * (SIZE / NUM_THREADS));
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    printf("Total iterations: %d\n", num_iterations);

    return 0;
}