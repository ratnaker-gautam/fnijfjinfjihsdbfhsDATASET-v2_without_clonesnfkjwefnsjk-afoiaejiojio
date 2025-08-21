//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: expert-level
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// Define a structure to store thread-specific data
typedef struct thread_data {
    int thread_id;
    int *shared_data;
} thread_data;

// Define a function to be executed by each thread
void *thread_func(void *arg) {
    // Get the thread-specific data
    thread_data *data = (thread_data *)arg;

    // Increment the shared data
    (*data->shared_data)++;

    // Print a message from the thread
    printf("Thread %d: Incremented shared data to %d\n", data->thread_id, *data->shared_data);

    // Return NULL to indicate successful execution
    return NULL;
}

int main() {
    // Create a shared data variable
    int shared_data = 0;

    // Create an array of thread-specific data structures
    thread_data thread_data[4];

    // Create an array of thread identifiers
    pthread_t thread_ids[4];

    // Create 4 threads
    for (int i = 0; i < 4; i++) {
        // Initialize the thread-specific data
        thread_data[i].thread_id = i;
        thread_data[i].shared_data = &shared_data;

        // Create the thread
        pthread_create(&thread_ids[i], NULL, thread_func, &thread_data[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    // Print the final value of the shared data
    printf("Shared data: %d\n", shared_data);

    return 0;
}