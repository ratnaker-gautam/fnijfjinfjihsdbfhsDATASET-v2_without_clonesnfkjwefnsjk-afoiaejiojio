//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 3
#define BUFFER_SIZE 256

// Structure to hold thread arguments
typedef struct {
    int thread_id;
    char message[BUFFER_SIZE];
} ThreadData;

// Function for error handling
void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Thread function
void *perform_task(void *data) {
    ThreadData *thread_data = (ThreadData *)data;
    
    // Simulating different outcomes based on thread_id
    if (thread_data->thread_id == 0) {
        // Normal operation
        printf("Thread %d: %s\n", thread_data->thread_id, thread_data->message);
    } else if (thread_data->thread_id == 1) {
        // Simulate an error
        handle_error("Simulated Error in Thread 1");
    } else if (thread_data->thread_id == 2) {
        // Simulate a resource issue
        printf("Thread %d: Warning - Resource usage is high\n", thread_data->thread_id);
        sleep(1); // Simulate some delay
        printf("Thread %d: %s\n", thread_data->thread_id, thread_data->message);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].thread_id = i;
        snprintf(thread_data[i].message, BUFFER_SIZE, "Hello from Thread %d", i);
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        rc = pthread_create(&threads[i], NULL, perform_task, (void *)&thread_data[i]);
        if (rc) {
            handle_error("Error creating thread");
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            handle_error("Error joining thread");
        }
    }

    printf("All threads have completed execution.\n");
    return 0;
}