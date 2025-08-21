//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_ARRAY_SIZE 100

typedef struct {
    int thread_id;
    int *array;
    size_t size;
} ThreadData;

void* perform_computation(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int sum = 0;

    // Perform some calculations
    for (size_t i = 0; i < data->size; i++) {
        sum += data->array[i];
    }

    printf("Thread %d calculated sum: %d\n", data->thread_id, sum);
    
    // Free the allocated memory
    free(data->array);
    free(data);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadData* data = (ThreadData*)malloc(sizeof(ThreadData));
        if (data == NULL) {
            fprintf(stderr, "Error allocating memory for thread data\n");
            return 1;
        }

        data->thread_id = i;
        // Randomly allocate memory for the array
        data->size = rand() % MAX_ARRAY_SIZE + 1; // Size between 1 and MAX_ARRAY_SIZE
        data->array = (int*)malloc(data->size * sizeof(int));
        if (data->array == NULL) {
            fprintf(stderr, "Error allocating memory for thread array\n");
            return 1;
        }

        // Initialize the array with random values
        for (size_t j = 0; j < data->size; j++) {
            data->array[j] = rand() % 10; // Random values between 0 and 9
        }

        rc = pthread_create(&threads[i], NULL, perform_computation, (void*)data);
        if (rc) {
            fprintf(stderr, "Error creating thread %d, return code: %d\n", i, rc);
            free(data->array);
            free(data);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have completed.\n");
    return 0;
}