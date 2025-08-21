//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define THREAD_COUNT 4

typedef struct {
    int *array;
    long long sum;
    int start;
    int end;
} ThreadData;

void *calculate_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->sum = 0;  // Initialize sum for this thread
    for (int i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }
    return NULL;
}

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize random number generator and fill the array
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;  // Random number between 0 and 99
    }

    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];
    int elements_per_thread = ARRAY_SIZE / THREAD_COUNT;

    // Create threads to calculate the sum
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * elements_per_thread;
        thread_data[i].end = (i + 1) * elements_per_thread;
        pthread_create(&threads[i], NULL, calculate_sum, &thread_data[i]);
    }

    // Wait for threads to finish and sum their results
    long long total_sum = 0;
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    // Output the result
    printf("Total Sum = %lld\n", total_sum);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}