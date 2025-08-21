//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

// Structure to hold thread arguments
typedef struct {
    int thread_id;
    int work_time;
} ThreadArgs;

// Function to emulate some work being done by each thread
void* perform_work(void* args) {
    ThreadArgs* thread_args = (ThreadArgs*) args;
    
    printf("Thread %d starting work for %d seconds...\n", thread_args->thread_id, thread_args->work_time);
    
    // Thread sleeps for a specified amount of time to simulate work
    sleep(thread_args->work_time);
    
    printf("Thread %d finished work!\n", thread_args->thread_id);
    
    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    ThreadArgs thread_args[NUM_THREADS];
    int rc;
    
    // Create threads and assign work time
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].work_time = rand() % 5 + 1; // Random work time between 1 and 5 seconds

        printf("Creating thread %d...\n", i);
        rc = pthread_create(&threads[i], NULL, perform_work, (void*)&thread_args[i]);
        
        if (rc) {
            printf("Error creating thread %d, return code: %d\n", i, rc);
            exit(-1);
        }
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d joined successfully.\n", i);
    }
    
    printf("All threads completed their work!\n");
    return 0;
}