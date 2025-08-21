//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100000000
#define MAX_THREADS 8

int *data;
int *result;

void *runner(void *arg) {
    int start_index = *(int *) arg;
    int end_index = start_index + SIZE / MAX_THREADS;
    int sum = 0;

    for (int i = start_index; i < end_index; i++) {
        sum += data[i];
    }

    result[start_index / SIZE] = sum;
    return NULL;
}

int main() {
    data = (int *) malloc(SIZE * sizeof(int));
    result = (int *) malloc(SIZE / MAX_THREADS * sizeof(int));

    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }

    pthread_t threads[MAX_THREADS];
    int thread_args[MAX_THREADS];

    clock_t start_time = clock();

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i] = i * SIZE / MAX_THREADS;
        pthread_create(&threads[i], NULL, runner, &thread_args[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();

    double elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    free(data);
    free(result);

    return 0;
}