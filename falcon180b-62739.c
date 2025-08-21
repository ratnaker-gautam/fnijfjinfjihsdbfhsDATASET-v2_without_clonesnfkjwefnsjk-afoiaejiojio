//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

int arr[MAX_SIZE];
int result = 0;

void *sum_array(void *arg) {
    int start, end, i;
    start = *(int*)arg;
    end = start + MAX_SIZE / MAX_THREADS;

    for (i = start; i < end; i++) {
        result += arr[i];
    }

    return NULL;
}

int main() {
    int i, num_threads;
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Starting benchmark...\n");
    fflush(stdout);

    getchar(); // Wait for user to press enter

    clock_t start_time = clock();

    num_threads = MAX_THREADS;

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_array, (void*)i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Elapsed time: %f seconds\n", elapsed_time);

    return 0;
}