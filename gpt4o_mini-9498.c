//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

double *array;
pthread_mutex_t mutex;

typedef struct {
    int thread_id;
    long start_index;
    long end_index;
} ThreadData;

void* benchmark_operation(void* thread_data) {
    ThreadData* data = (ThreadData*) thread_data;
    int thread_id = data->thread_id;
    long start_index = data->start_index;
    long end_index = data->end_index;

    double sum = 0.0;
    for (long i = start_index; i < end_index; i++) {
        sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    printf("Thread %d: Calculated sum from index %ld to %ld = %lf\n", thread_id, start_index, end_index, sum);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

long getRandomLong(long min, long max) {
    return (rand() % (max - min + 1)) + min;
}

void initialize_array() {
    array = (double*)malloc(ARRAY_SIZE * sizeof(double));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    for (long i = 0; i < ARRAY_SIZE; i++) {
        array[i] = (double)getRandomLong(1, 1000);
    }
}

void free_array() {
    free(array);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long chunk_size = ARRAY_SIZE / NUM_THREADS;
    clock_t start_time, end_time;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the array with random values
    initialize_array();

    // Start Performance Benchmarking
    start_time = clock();

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1) * chunk_size;

        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE; // Last thread takes the remainder
        }

        pthread_create(&threads[i], NULL, benchmark_operation, (void*)&thread_data[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Stop Performance Benchmarking
    end_time = clock();

    // Calculate total time taken
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Total time taken: %lf seconds\n", time_taken);

    // Cleanup
    free_array();
    pthread_mutex_destroy(&mutex);

    return 0;
}