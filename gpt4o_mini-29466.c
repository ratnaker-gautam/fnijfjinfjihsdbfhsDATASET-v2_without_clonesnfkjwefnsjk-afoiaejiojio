//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 256

typedef struct {
    int thread_id;
    char message[BUFFER_SIZE];
} ThreadData;

void* thread_function(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    
    // Simulate some work
    sleep(rand() % 3);
    
    // Introduce some artificial error
    if (data->thread_id == 2) {
        strcpy(data->message, "Error: Custom error in thread 2");
        return (void*)data->message;
    }

    strcpy(data->message, "Thread completed successfully");
    return (void*)data->message;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    void* status;
    int rc;

    // Initialize random seed for simulating work
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        rc = pthread_create(&threads[i], NULL, thread_function, (void*)&thread_data[i]);
        
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, %s\n", i, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }

    // Join threads and handle their completion status
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            fprintf(stderr, "Error: Unable to join thread %d, %s\n", i, strerror(errno));
            continue;
        }
        
        // Check the returned status for errors
        if (status == NULL) {
            fprintf(stderr, "Thread %d returned NULL status\n", i);
        } else {
            printf("Thread %d: %s\n", i, (char*)status);
        }
    }

    // Clean up and finish
    printf("Main program exiting.\n");
    return EXIT_SUCCESS;
}