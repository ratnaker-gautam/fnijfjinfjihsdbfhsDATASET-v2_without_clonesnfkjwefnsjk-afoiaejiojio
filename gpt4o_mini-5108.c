//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define THREAD_COUNT 8

typedef struct {
    int *array;
    long long sum;
    int start_index;
    int end_index;
} ThreadData;

void *calculate_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->sum = 0;

    for (int i = data->start_index; i < data->end_index; ++i) {
        data->sum += data->array[i];
    }

    pthread_exit(NULL);
}

void generate_random_array(int *array, int size) {
    srand(time(NULL));
    
    for (int i = 0; i < size; ++i) {
        array[i] = rand() % 100;
    }
}

long long parallel_sum(int *array, int size) {
    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];
    long long total_sum = 0;
    int chunk_size = size / THREAD_COUNT;

    for (int i = 0; i < THREAD_COUNT; ++i) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1 == THREAD_COUNT) ? size : (i + 1) * chunk_size;

        pthread_create(&threads[i], NULL, calculate_sum, (void *)&thread_data[i]);
    }

    for (int i = 0; i < THREAD_COUNT; ++i) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    return total_sum;
}

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if(!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    generate_random_array(array, ARRAY_SIZE);
    
    clock_t start_time = clock();
    long long total_sum = parallel_sum(array, ARRAY_SIZE);
    clock_t end_time = clock();

    printf("Total sum of the array: %lld\n", total_sum);
    printf("Execution time: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    free(array);
    return EXIT_SUCCESS;
}