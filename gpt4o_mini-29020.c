//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

// Structure to pass to each thread
typedef struct {
    int thread_id;
    int count_to;
} thread_data_t;

// Function each thread will execute
void* perform_count(void* threadarg) {
    // Unpack the arguments
    thread_data_t *data = (thread_data_t *) threadarg;
    int thread_id = data->thread_id;
    int count_to = data->count_to;

    printf("Thread %d starting counting up to %d!\n", thread_id, count_to);
    
    for (int i = 1; i <= count_to; i++) {
        printf("Thread %d: %d\n", thread_id, i);
        fflush(stdout); // Ensure immediate printing
        sleep(1); // Sleep for a second to simulate work
    }

    printf("Thread %d finished counting!\n", thread_id);
    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data_array[NUM_THREADS];
    int rc;
    
    printf("Welcome to the Energetic Counting Threads Program!\n\n");

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].thread_id = i + 1; // Assigning thread ID (1-based)
        thread_data_array[i].count_to = MAX_COUNT; // Number to count to

        printf("Creating thread %d...\n", i + 1);
        rc = pthread_create(&threads[i], NULL, perform_count, (void *)&thread_data_array[i]);
        
        if (rc) {
            printf("Error: unable to create thread %d, %d\n", i + 1, rc);
            exit(-1);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d has been joined!\n", i + 1);
    }

    printf("\nAll threads completed their work! Exiting the main program.\n");
    pthread_exit(NULL); // Clean exit
}