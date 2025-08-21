//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

// Structure to hold thread data
typedef struct {
    int thread_id;
    int start_count;
} thread_data_t;

// Function to perform a mind-bending counting task
void* mind_bending_task(void* threadarg) {
    thread_data_t *data = (thread_data_t *) threadarg;
    int thread_id = data->thread_id;
    int start_count = data->start_count;
    
    printf("Thread %d starting at count %d...\n", thread_id, start_count);
    
    for (int count = start_count; count < start_count + MAX_COUNT; count++) {
        // Simulate some mind-bending calculation
        int result = (count * count) % (thread_id + 1);
        printf("Thread %d counts: %d, result: %d\n", thread_id, count, result);
        sleep(1); // Sleep for 1 second to let the mind bend
    }
    
    printf("Thread %d completed its task!\n", thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;
    
    // Create and launch a pool of threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_count = i * MAX_COUNT; // Unique starting point for each thread
        
        printf("Creating thread %d...\n", i);
        rc = pthread_create(&threads[i], NULL, mind_bending_task, (void *)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d. Code: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("All threads completed their tasks successfully. Mind-bending adventure done!\n");
    
    pthread_exit(NULL);
}