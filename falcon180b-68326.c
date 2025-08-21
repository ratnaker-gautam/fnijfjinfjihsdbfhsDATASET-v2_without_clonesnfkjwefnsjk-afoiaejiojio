//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_THREADS 8

// Struct to hold thread data
typedef struct {
    int id;
    int start_idx;
    int end_idx;
} thread_data_t;

// Function to be executed by each thread
void *sum_array_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int start_idx = data->start_idx;
    int end_idx = data->end_idx;
    int sum = 0;

    // Sum the elements in the given range
    for (int i = start_idx; i <= end_idx; i++) {
        sum += i;
    }

    // Print the sum and thread ID
    printf("Thread %d summed elements %d to %d, sum is %d\n", data->id, start_idx, end_idx, sum);

    return NULL;
}

int main() {
    int num_threads = 4;
    int num_elements = 100;
    int element_size = sizeof(int);

    // Allocate memory for the array and initialize it with values
    int *array = (int *) malloc(num_elements * element_size);
    for (int i = 0; i < num_elements; i++) {
        array[i] = i;
    }

    // Calculate the number of elements per thread
    int elements_per_thread = num_elements / num_threads;

    // Allocate memory for the thread data
    thread_data_t *thread_data = (thread_data_t *) malloc(num_threads * sizeof(thread_data_t));

    // Initialize the thread data
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].id = i;
        thread_data[i].start_idx = i * elements_per_thread;
        thread_data[i].end_idx = (i == num_threads - 1)? num_elements - 1 : (i + 1) * elements_per_thread - 1;
    }

    // Create the threads
    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_array_thread, &thread_data[i]);
    }

    // Join the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free memory
    free(array);
    free(thread_data);

    return 0;
}