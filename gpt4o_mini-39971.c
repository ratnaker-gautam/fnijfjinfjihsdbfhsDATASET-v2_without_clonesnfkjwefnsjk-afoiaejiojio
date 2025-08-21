//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FIB 20

// Shared data
long long fibonacci[MAX_FIB];
int fib_count = 0;
pthread_mutex_t lock;

// Function to calculate Fibonacci sequence
void* compute_fibonacci(void* arg) {
    printf("Computing Fibonacci sequence...\n");
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    fib_count = 2; // Starting from the first two numbers

    for (int i = 2; i < MAX_FIB; i++) {
        fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
        fib_count++;
        sleep(1); // Simulate time-consuming computation
    }
    
    return NULL;
}

// Function to visualize the Fibonacci sequence
void* visualize_fibonacci(void* arg) {
    while (fib_count < MAX_FIB) {
        pthread_mutex_lock(&lock);
        if (fib_count > 0) {
            printf("Fibonacci Number %2d: %lld | ", fib_count - 1, fibonacci[fib_count - 1]);
            for (long long j = 0; j < fibonacci[fib_count - 1] / 100; j++) {
                printf("*");
            }
            printf("\n");
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Wait before updating visualization
    }

    return NULL;
}

int main() {
    pthread_t fib_thread, vis_thread;
    pthread_mutex_init(&lock, NULL);

    pthread_create(&fib_thread, NULL, compute_fibonacci, NULL);
    pthread_create(&vis_thread, NULL, visualize_fibonacci, NULL);

    // Wait for both threads to finish
    pthread_join(fib_thread, NULL);
    pthread_join(vis_thread, NULL);

    pthread_mutex_destroy(&lock);

    printf("Fibonacci computation completed.\n");
    return 0;
}