//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4
#define ARRAY_SIZE 1000

int array[ARRAY_SIZE];
long partial_sums[MAX_THREADS];
pthread_t threads[MAX_THREADS];
pthread_mutex_t mutex;

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data;

void* sum_array(void* arg) {
    thread_data* data = (thread_data*)arg;
    long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += array[i];
    }

    // Lock mutex before updating shared partial sum
    pthread_mutex_lock(&mutex);
    partial_sums[data->thread_id] = sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random integers between 0 and 99
    }
}

int main() {
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize array with random values
    initialize_array();

    int chunk_size = ARRAY_SIZE / MAX_THREADS;
    
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data* data = (thread_data*)malloc(sizeof(thread_data)); // Allocate memory for thread data
        data->thread_id = i;
        data->start_index = i * chunk_size;
        if (i == MAX_THREADS - 1) {
            data->end_index = ARRAY_SIZE; // Last thread handles the remainder
        } else {
            data->end_index = (i + 1) * chunk_size;
        }

        pthread_create(&threads[i], NULL, sum_array, (void*)data);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum from partial sums
    long total_sum = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        total_sum += partial_sums[i];
    }

    // Output the result
    printf("Total Sum: %ld\n", total_sum);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}