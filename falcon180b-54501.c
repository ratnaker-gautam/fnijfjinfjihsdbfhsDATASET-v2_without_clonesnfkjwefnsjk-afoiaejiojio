//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_THREADS 4
#define ARRAY_SIZE 1000000

int *array;
int num_threads;
int thread_id;
int chunk_size;
int sum = 0;

// Function to calculate the sum of elements in the array
void *sum_array(void *arg) {
    int start = (thread_id - 1) * chunk_size;
    int end = start + chunk_size - 1;
    if (thread_id == num_threads) {
        end = ARRAY_SIZE - 1;
    }
    for (int i = start; i <= end; i++) {
        sum += array[i];
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    num_threads = rand() % MAX_NUM_THREADS + 1;
    printf("Number of threads: %d\n", num_threads);
    array = (int *) malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }
    int chunk_size_temp = ARRAY_SIZE / num_threads;
    chunk_size = chunk_size_temp;
    if (chunk_size_temp % num_threads!= 0) {
        chunk_size++;
    }
    pthread_t threads[MAX_NUM_THREADS];
    for (int i = 0; i < num_threads; i++) {
        thread_id = i + 1;
        pthread_create(&threads[i], NULL, sum_array, (void *) &thread_id);
    }
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Sum of array: %d\n", sum);
    free(array);
    return 0;
}