//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define ARRAY_SIZE 10

typedef struct {
    int thread_id;
    int *array;
    pthread_mutex_t *mutex;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;

    // Allocate memory for the array
    int *local_array = (int *) malloc(ARRAY_SIZE * sizeof(int));
    if (local_array == NULL) {
        fprintf(stderr, "Thread %d: Memory allocation failed\n", data->thread_id);
        pthread_exit(NULL);
    }

    // Fill the array with random numbers
    srand(time(NULL) + data->thread_id);  // Seed random with unique value per thread
    for (int i = 0; i < ARRAY_SIZE; i++) {
        local_array[i] = rand() % 100;  // Random number from 0 to 99
    }

    // Lock mutex to prevent simultaneous access to shared data during printing
    pthread_mutex_lock(data->mutex);
    printf("Thread %d: Generated Array: ", data->thread_id);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", local_array[i]);
    }
    printf("\n");
    pthread_mutex_unlock(data->mutex);

    // Simulate some processing by modifying the array
    for (int j = 0; j < ARRAY_SIZE; j++) {
        local_array[j] += data->thread_id;  // Example processing
    }

    // Lock to print the modified array
    pthread_mutex_lock(data->mutex);
    printf("Thread %d: Modified Array: ", data->thread_id);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", local_array[i]);
    }
    printf("\n");
    pthread_mutex_unlock(data->mutex);

    // Free the allocated memory
    free(local_array);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    pthread_mutex_t mutex;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].mutex = &mutex;

        // Create a new thread
        if (pthread_create(&threads[i], NULL, thread_function, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    printf("All threads have completed execution.\n");
    return 0;
}