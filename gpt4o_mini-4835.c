//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int *array;
    long start;
    long end;
    long *result;
} thread_data_t;

void *sum_array(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    long sum = 0;

    for (long i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }

    *(data->result) = sum;
    return NULL;
}

void generate_random_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

long parallel_sum(int *array, int size) {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    long results[NUM_THREADS];
    long segment_size = size / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * segment_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? size : (i + 1) * segment_size;
        thread_data[i].result = &results[i];

        if (pthread_create(&threads[i], NULL, sum_array, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    return total_sum;
}

int main() {
    srand(time(NULL));
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    generate_random_array(array, ARRAY_SIZE);

    clock_t start = clock();
    long total_sum = parallel_sum(array, ARRAY_SIZE);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Total sum: %ld\n", total_sum);
    printf("Time taken: %f seconds\n", time_taken);

    free(array);
    return EXIT_SUCCESS;
}