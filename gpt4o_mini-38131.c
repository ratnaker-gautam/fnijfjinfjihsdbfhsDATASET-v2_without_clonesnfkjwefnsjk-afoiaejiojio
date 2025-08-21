//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int *array;
long long sum = 0;

void *partial_sum(void *arg) {
    long long local_sum = 0;
    int thread_id = *(int *)arg;
    int start_index = thread_id * (ARRAY_SIZE / NUM_THREADS);
    int end_index = start_index + (ARRAY_SIZE / NUM_THREADS);
    
    for (int i = start_index; i < end_index; i++) {
        local_sum += array[i];
    }

    sum += local_sum;
    return NULL;
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Fill with random numbers between 0 and 99
    }
}

int main() {
    srand(time(NULL));
    array = (int *)malloc(ARRAY_SIZE * sizeof(int));

    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    initialize_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads to calculate the sum in parallel
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, partial_sum, (void *)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum of array elements: %lld\n", sum);

    free(array);
    return 0;
}