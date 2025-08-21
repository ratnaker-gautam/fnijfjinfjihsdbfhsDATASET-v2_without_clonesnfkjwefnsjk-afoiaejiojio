//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the error codes
#define ERROR_SUCCESS 0
#define ERROR_INVALID_ARGUMENT 1
#define ERROR_MEMORY_ALLOCATION_FAILED 2

// Define the thread data structure
typedef struct {
    int thread_id;
    int error_code;
} thread_data_t;

// Define the thread function
void *thread_function(void *arg) {
    // Get the thread data
    thread_data_t *thread_data = (thread_data_t *)arg;

    // Check if the thread ID is valid
    if (thread_data->thread_id < 0 || thread_data->thread_id >= MAX_THREADS) {
        thread_data->error_code = ERROR_INVALID_ARGUMENT;
        return NULL;
    }

    // Allocate memory for the thread's data
    int *thread_data_ptr = malloc(sizeof(int));
    if (thread_data_ptr == NULL) {
        thread_data->error_code = ERROR_MEMORY_ALLOCATION_FAILED;
        return NULL;
    }

    // Initialize the thread's data
    *thread_data_ptr = thread_data->thread_id;

    // Sleep for a random amount of time
    sleep(rand() % 5);

    // Free the memory allocated for the thread's data
    free(thread_data_ptr);

    // Return the thread's data
    return thread_data;
}

// Define the main function
int main(void) {
    // Create an array of thread IDs
    pthread_t thread_ids[MAX_THREADS];

    // Create an array of thread data
    thread_data_t thread_data[MAX_THREADS];

    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_id = i;
        if (pthread_create(&thread_ids[i], NULL, thread_function, &thread_data[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(thread_ids[i], (void **)&thread_data[i]) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }

        // Check if the thread exited with an error
        if (thread_data[i].error_code != ERROR_SUCCESS) {
            switch (thread_data[i].error_code) {
                case ERROR_INVALID_ARGUMENT:
                    fprintf(stderr, "Thread %d exited with error: Invalid argument\n", thread_data[i].thread_id);
                    break;
                case ERROR_MEMORY_ALLOCATION_FAILED:
                    fprintf(stderr, "Thread %d exited with error: Memory allocation failed\n", thread_data[i].thread_id);
                    break;
                default:
                    fprintf(stderr, "Thread %d exited with unknown error\n", thread_data[i].thread_id);
            }
        }
    }

    return EXIT_SUCCESS;
}