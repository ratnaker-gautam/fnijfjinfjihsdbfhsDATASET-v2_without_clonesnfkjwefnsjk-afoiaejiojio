//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUMBERS 1000000

int numbers[MAX_NUMBERS];
int results[NUM_THREADS];

void *sum_thread(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_NUMBERS / NUM_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    results[*(int *) arg] = sum;

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, sum_thread, &thread_args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}