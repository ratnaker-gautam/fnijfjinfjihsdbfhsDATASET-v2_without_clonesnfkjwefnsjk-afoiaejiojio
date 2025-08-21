//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    int* array;
    long start;
    long end;
    long sum;
} ThreadData;

void* compute_sum(void* args) {
    ThreadData* data = (ThreadData*)args;
    data->sum = 0;

    for (long i = data->start; i < data->end; ++i) {
        data->sum += data->array[i];
    }
    return NULL;
}

void print_array(int* array, long size) {
    for (long i = 0; i < size; ++i) {
        if (i > 0) printf(", ");
        printf("%d", array[i]);
    }
    printf("\n");
}

void fill_array(int* array, long size) {
    for (long i = 0; i < size; ++i) {
        array[i] = rand() % 100; // Random values from 0 to 99
    }
}

int main() {
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    fill_array(array, ARRAY_SIZE);
    // Uncomment below to print the generated array
    // print_array(array, ARRAY_SIZE);

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    long chunk_size = ARRAY_SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; ++i) {
        threadData[i].array = array;
        threadData[i].start = i * chunk_size;
        threadData[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, compute_sum, &threadData[i]);
    }

    long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
        total_sum += threadData[i].sum;
    }

    printf("Total sum of the array: %ld\n", total_sum);

    free(array);
    return 0;
}