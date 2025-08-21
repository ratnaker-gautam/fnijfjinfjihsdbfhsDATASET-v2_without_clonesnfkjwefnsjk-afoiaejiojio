//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 10000000 // 10 million elements
#define NUM_THREADS 4 // Number of threads to use

typedef struct {
    int *array;
    long start;
    long end;
    long sum;
} ThreadData;

void *calculate_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->sum = 0;

    for(long i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }
    
    return NULL;
}

long parallel_sum(int *array, long size) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long sum = 0;

    long chunk_size = size / NUM_THREADS;

    for(int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * chunk_size;
        // Ensure the last thread processes any remaining elements
        thread_data[i].end = (i == NUM_THREADS - 1) ? size : (i + 1) * chunk_size;

        pthread_create(&threads[i], NULL, calculate_sum, (void *)&thread_data[i]);
    }

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        sum += thread_data[i].sum;
    }

    return sum;
}

void fill_array(int *array, long size) {
    srand(time(NULL));
    
    for(long i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers in the range 0 to 99
    }
}

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return EXIT_FAILURE;
    }

    fill_array(array, ARRAY_SIZE);

    clock_t start_time = clock();
    long total_sum = parallel_sum(array, ARRAY_SIZE);
    clock_t end_time = clock();

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Total Sum: %ld\n", total_sum);
    printf("Time taken for parallel sum: %.5f seconds\n", time_taken);

    free(array);
    return EXIT_SUCCESS;
}