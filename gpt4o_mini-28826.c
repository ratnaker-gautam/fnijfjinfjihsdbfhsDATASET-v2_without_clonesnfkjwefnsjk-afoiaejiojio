//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int *array;
    long long start_index;
    long long end_index;
    long long result;
} ThreadData;

void* sum_array_segment(void* arg) {
    ThreadData *data = (ThreadData *)arg;
    long long sum = 0;
    for (long long i = data->start_index; i < data->end_index; i++) {
        sum += data->array[i];
    }
    data->result = sum;
    pthread_exit(NULL);
}

void calculate_sum(int *array, long long size) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long long segment_size = size / NUM_THREADS;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * segment_size;
        // Ensure the last thread goes to the end of the array
        thread_data[i].end_index = (i == NUM_THREADS - 1) ? size : (i + 1) * segment_size;
        thread_data[i].result = 0;
        pthread_create(&threads[i], NULL, sum_array_segment, (void *)&thread_data[i]);
    }

    // Join threads and sum results
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].result;
    }

    printf("Total Sum: %lld\n", total_sum);
}

void fill_array_with_random_numbers(int *array, long long size) {
    for (long long i = 0; i < size; i++) {
        array[i] = rand() % 100; // Fill with random numbers between 0-99
    }
}

int main() {
    srand(time(NULL));

    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return EXIT_FAILURE;
    }

    fill_array_with_random_numbers(array, ARRAY_SIZE);

    clock_t start_time = clock();
    calculate_sum(array, ARRAY_SIZE);
    clock_t end_time = clock();

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken to calculate sum: %.6f seconds\n", time_taken);

    free(array);
    return EXIT_SUCCESS;
}