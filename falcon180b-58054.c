//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MIN_VALUE -1000
#define MAX_VALUE 1000
#define NUM_THREADS 4
#define NUM_ITERATIONS 100

int arr[SIZE];
int results[NUM_THREADS];
pthread_t threads[NUM_THREADS];

void *runner(void *arg) {
    int threadId = *(int *) arg;
    int startIndex = threadId * SIZE / NUM_THREADS;
    int endIndex = (threadId + 1) * SIZE / NUM_THREADS;
    int sum = 0;

    for (int i = startIndex; i < endIndex; i++) {
        sum += arr[i];
    }

    results[threadId] = sum;
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int totalSum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        totalSum += results[i];
    }

    double avg = (double) totalSum / SIZE;
    printf("Average: %.2f\n", avg);

    return 0;
}