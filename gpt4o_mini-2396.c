//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>
#include <time.h>

#define MAX_ELEMENTS 1000000
#define NUM_THREADS 4

typedef struct {
    int* array;
    int start;
    int end;
    int thread_id;
} ThreadData;

void* sum_array(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long long* result = malloc(sizeof(long long));
    *result = 0;

    for (int i = data->start; i < data->end; i++) {
        *result += data->array[i];
    }

    pthread_exit(result);
}

void populate_array(int* array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;  // Fill array with numbers between 0 and 999
    }
}

long long parallel_sum(int* array, int size) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long long total_sum = 0;
    int segment_size = size / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * segment_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? size : (i + 1) * segment_size;
        thread_data[i].thread_id = i;

        if (pthread_create(&threads[i], NULL, sum_array, (void*)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        long long* partial_sum;
        if (pthread_join(threads[i], (void**)&partial_sum) != 0) {
            perror("Failed to join thread");
            exit(EXIT_FAILURE);
        }
        total_sum += *partial_sum;
        free(partial_sum);
    }
    
    return total_sum;
}

int main() {
    int* array = malloc(MAX_ELEMENTS * sizeof(int));
    if (array == NULL) {
        perror("Failed to allocate memory for the array");
        return EXIT_FAILURE;
    }

    populate_array(array, MAX_ELEMENTS);
    
    clock_t start = clock();
    long long total_sum = parallel_sum(array, MAX_ELEMENTS);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total Sum: %lld\n", total_sum);
    printf("Time taken: %f seconds\n", time_spent);

    free(array);
    return 0;
}