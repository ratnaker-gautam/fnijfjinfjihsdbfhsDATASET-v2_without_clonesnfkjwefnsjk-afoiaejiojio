//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 5

// Structure to hold thread arguments
typedef struct {
    int id;         // Thread ID
    int start_value; // Value from which the countdown starts
} thread_data_t;

// Countdown function that each thread will execute
void* countdown(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    int id = data->id;
    int value = data->start_value;

    printf("Thread %d: Starting countdown from %d\n", id, value);
    while (value >= 0) {
        printf("Thread %d: %d\n", id, value);
        sleep(1);  // Sleep for 1 second to simulate countdown
        value--;
    }
    printf("Thread %d: Countdown finished\n", id);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS]; // Array to hold thread identifiers
    thread_data_t thread_data[MAX_THREADS]; // Array to hold thread data

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i + 1; // Assign thread ID (1-based)
        thread_data[i].start_value = rand() % 10 + 1; // Random start value between 1 and 10

        // Create a new thread
        if (pthread_create(&threads[i], NULL, countdown, (void*)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            return 1;
        }
    }

    printf("All threads have completed their countdowns.\n");
    return 0;
}