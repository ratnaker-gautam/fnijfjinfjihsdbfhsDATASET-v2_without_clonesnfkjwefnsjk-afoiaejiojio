//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000000
#define MAX_THREADS 8

int arr[MAX_SIZE];

void init_array(int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
}

void *thread_func(void *param) {
    int start = *(int *)param;
    int end = start + MAX_SIZE / MAX_THREADS;

    for (int i = start; i < end; i++) {
        arr[i] += 1;
    }

    return NULL;
}

int main() {
    int num_threads;
    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    pthread_t threads[MAX_THREADS];
    int thread_sizes[MAX_THREADS];

    int size = MAX_SIZE / num_threads;

    init_array(MAX_SIZE);

    for (int i = 0; i < num_threads; i++) {
        thread_sizes[i] = size;
        if (i == num_threads - 1) {
            thread_sizes[i] = MAX_SIZE - (num_threads - 1) * size;
        }

        pthread_create(&threads[i], NULL, thread_func, &thread_sizes[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        if (arr[i]!= i + 1) {
            printf("Error: Array element %d is not equal to %d\n", i, i + 1);
            return 1;
        }
    }

    printf("Benchmark completed successfully!\n");
    return 0;
}