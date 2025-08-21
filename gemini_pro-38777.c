//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Structure to hold thread-specific data
typedef struct thread_data_t {
    int thread_id;
    int num_iterations;
    int *shared_array;
} thread_data_t;

// Thread function to perform memory allocation and deallocation
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    // Allocate memory for the local array
    int *local_array = malloc(data->num_iterations * sizeof(int));
    if (local_array == NULL) {
        fprintf(stderr, "Error allocating memory for local array in thread %d\n", data->thread_id);
        return NULL;
    }

    // Initialize the local array with random values
    for (int i = 0; i < data->num_iterations; i++) {
        local_array[i] = rand() % 100;
    }

    // Update the shared array with the sum of the local array
    for (int i = 0; i < data->num_iterations; i++) {
        data->shared_array[i] += local_array[i];
    }

    // Deallocate the memory for the local array
    free(local_array);

    return NULL;
}

int main() {
    // Create a shared array
    int *shared_array = malloc(100 * sizeof(int));
    if (shared_array == NULL) {
        fprintf(stderr, "Error allocating memory for shared array\n");
        return EXIT_FAILURE;
    }

    // Initialize the shared array to zero
    for (int i = 0; i < 100; i++) {
        shared_array[i] = 0;
    }

    // Create thread data structures
    thread_data_t thread_data[4];

    // Create threads
    pthread_t threads[4];
    for (int i = 0; i < 4; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_iterations = 25;
        thread_data[i].shared_array = shared_array;
        if (pthread_create(&threads[i], NULL, thread_function, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < 4; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Print the shared array
    for (int i = 0; i < 100; i++) {
        printf("%d ", shared_array[i]);
    }
    printf("\n");

    // Deallocate the memory for the shared array
    free(shared_array);

    return EXIT_SUCCESS;
}