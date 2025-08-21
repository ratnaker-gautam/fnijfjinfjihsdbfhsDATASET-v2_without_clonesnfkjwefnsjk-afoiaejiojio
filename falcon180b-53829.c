//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 16
#define NUM_ITERATIONS 100000000
#define ARRAY_SIZE 1000000

int shared_array[ARRAY_SIZE];
int thread_results[MAX_NUM_THREADS];
pthread_t threads[MAX_NUM_THREADS];
int num_threads;

void *runner(void *arg) {
    int start = *(int *) arg;
    int end = start + ARRAY_SIZE / num_threads;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += shared_array[i];
    }

    thread_results[*(int *) arg] = sum;
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = rand() % 100;
    }

    printf("Enter number of threads (1-%d): ", MAX_NUM_THREADS);
    scanf("%d", &num_threads);

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < num_threads; i++) {
        total_sum += thread_results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}