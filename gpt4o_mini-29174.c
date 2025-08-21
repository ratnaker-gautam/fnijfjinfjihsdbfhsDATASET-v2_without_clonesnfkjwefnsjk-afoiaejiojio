//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_VALUE 1000

// Shared data structure
typedef struct {
    int start;
    int end;
    long long sum;
    pthread_mutex_t *mutex;
} thread_data;

// Function that each thread will execute
void* calculate_sum_of_squares(void* arg) {
    thread_data *data = (thread_data *)arg;
    long long local_sum = 0;

    for (int i = data->start; i <= data->end; i++) {
        local_sum += (long long)i * i;
    }

    // Lock the mutex before updating the shared sum
    pthread_mutex_lock(data->mutex);
    data->sum += local_sum;
    pthread_mutex_unlock(data->mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data thread_data_array[NUM_THREADS];
    pthread_mutex_t mutex;
    long long total_sum = 0;

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Determine the range for each thread
    int range_per_thread = MAX_VALUE / NUM_THREADS;

    // Create threads and assign tasks
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].start = i * range_per_thread + 1;
        thread_data_array[i].end = (i + 1) * range_per_thread;
        thread_data_array[i].sum = 0;
        thread_data_array[i].mutex = &mutex;

        // Create the thread
        if (pthread_create(&threads[i], NULL, calculate_sum_of_squares, (void *)&thread_data_array[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data_array[i].sum;
    }

    // Cleanup
    pthread_mutex_destroy(&mutex);

    // Print the total sum of squares
    printf("Total sum of squares from 1 to %d is %lld\n", MAX_VALUE, total_sum);

    return 0;
}