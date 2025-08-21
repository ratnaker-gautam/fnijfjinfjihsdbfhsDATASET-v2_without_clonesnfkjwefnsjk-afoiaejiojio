//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <semaphore.h>

#define NUM_THREADS 8
#define MAX_NUM 100000

typedef struct {
    int start;
    int end;
} thread_args;

// Global variables
int fibonacci_numbers[MAX_NUM + 1];
sem_t mutex;

void* calculate_fibonacci(void* args) {
    thread_args* arg = (thread_args*)args;
    int start = arg->start;
    int end = arg->end;

    for (int i = start; i < end; i++) {
        if (i <= 1) {
            fibonacci_numbers[i] = i;
        } else {
            fibonacci_numbers[i] = fibonacci_numbers[i-1] + fibonacci_numbers[i-2];
        }
    }

    sem_post(&mutex);
    return NULL;
}

int main() {
    // Initialize semaphore
    sem_init(&mutex, 0, 1);

    // Create threads
    pthread_t threads[NUM_THREADS];
    thread_args thread_args_array[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args_array[i].start = i * (MAX_NUM / NUM_THREADS);
        thread_args_array[i].end = (i + 1) * (MAX_NUM / NUM_THREADS);
        pthread_create(&threads[i], NULL, calculate_fibonacci, &thread_args_array[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the Fibonacci sequence
    for (int i = 0; i < 100; i++) {
        printf("%d ", fibonacci_numbers[i]);
    }
    printf("\n");

    return 0;
}