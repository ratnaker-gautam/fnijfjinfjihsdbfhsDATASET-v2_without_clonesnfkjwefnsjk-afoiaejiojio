//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int *array;
    long long start;
    long long end;
    long long result;
} ThreadData;

void* sum_section(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    long long sum = 0;
    for (long long i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }
    data->result = sum;
    return NULL;
}

void fill_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

long long sum_array(int *array, size_t size) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long long section_size = size / NUM_THREADS;
    long long total_sum = 0;
    
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * section_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? size : (i + 1) * section_size; // Consider the last thread taking the remainder
        thread_data[i].result = 0;
        pthread_create(&threads[i], NULL, sum_section, &thread_data[i]);
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].result;
    }
    
    return total_sum;
}

int main() {
    srand(time(NULL));
    int *array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    fill_array(array, ARRAY_SIZE);
    
    long long sum = sum_array(array, ARRAY_SIZE);
    printf("Sum of array: %lld\n", sum);
    
    free(array);
    return 0;
}