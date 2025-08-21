//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    int *array;
    long long sum;
    int start;
    int end;
} ThreadData;

void* calculate_sum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->sum = 0;

    for (int i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }

    return NULL;
}

void benchmark(void (*func)(int*, int), int* array, int size) {
    clock_t start = clock();
    func(array, size);
    clock_t end = clock();

    double cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", cpu_time_used);
}

void simple_sum(int* array, int size) {
    long long total = 0;

    for (int i = 0; i < size; i++) {
        total += array[i];
    }

    printf("Simple sum: %lld\n", total);
}

void parallel_sum(int* array, int size){
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int chunk_size = size / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? size : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_data[i]);
    }

    long long total = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total += thread_data[i].sum;
    }

    printf("Parallel sum: %lld\n", total);
}

int main() {
    int *array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Populate array with random numbers
    srand((unsigned int)time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    printf("Benchmarking Simple Sum:\n");
    benchmark(simple_sum, array, ARRAY_SIZE);

    printf("Benchmarking Parallel Sum:\n");
    benchmark(parallel_sum, array, ARRAY_SIZE);

    free(array);
    return 0;
}