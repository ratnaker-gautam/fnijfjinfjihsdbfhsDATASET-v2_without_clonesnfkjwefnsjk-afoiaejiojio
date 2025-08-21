//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FIB 30  // Maximum Fibonacci numbers to compute

// Fibonacci number array
unsigned long long fibonacci[MAX_FIB];

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to calculate Fibonacci numbers
void* calculate_fibonacci(void* arg) {
    for (int i = 0; i < MAX_FIB; i++) {
        if (i == 0) {
            fibonacci[i] = 0;
        } else if (i == 1) {
            fibonacci[i] = 1;
        } else {
            fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
        }
        pthread_mutex_lock(&mutex);
        printf("Calculated Fibonacci[%d] = %llu\n", i, fibonacci[i]);
        pthread_mutex_unlock(&mutex);
        usleep(500000); // Delay for visualization effect
    }
    return NULL;
}

// Thread function to visualize Fibonacci numbers
void* visualize_fibonacci(void* arg) {
    for (int i = 0; i < MAX_FIB; i++) {
        pthread_mutex_lock(&mutex);
        printf("Visualizing: Fibonacci[%d] = %llu\n", i, fibonacci[i]);
        fflush(stdout);
        pthread_mutex_unlock(&mutex);
        usleep(1000000); // Visualization delay
    }
    return NULL;
}

int main() {
    pthread_t calc_thread, visual_thread;

    // Create the Fibonacci calculation thread
    if (pthread_create(&calc_thread, NULL, calculate_fibonacci, NULL)) {
        fprintf(stderr, "Error creating calculation thread\n");
        return 1;
    }

    // Create the Fibonacci visualization thread
    if (pthread_create(&visual_thread, NULL, visualize_fibonacci, NULL)) {
        fprintf(stderr, "Error creating visualization thread\n");
        return 1;
    }

    // Wait for both threads to complete
    pthread_join(calc_thread, NULL);
    pthread_join(visual_thread, NULL);
    
    // Cleanup and exit
    pthread_mutex_destroy(&mutex);
    return 0;
}