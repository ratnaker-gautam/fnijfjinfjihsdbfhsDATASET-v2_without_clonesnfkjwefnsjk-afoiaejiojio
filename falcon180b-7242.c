//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Forward declaration of thread function
void *thread_function(void *arg);

// Global variable to store the sum of all numbers
int sum = 0;

// Function to create and start threads
void create_threads(int num_threads, int *data) {
    int i;
    pthread_t threads[num_threads];

    // Create and start threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join all threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Thread function to calculate the sum of a range of numbers
void *thread_function(void *arg) {
    int start = *(int *) arg;
    int end = start + 10;

    int i;
    for (i = start; i <= end; i++) {
        sum += i;
    }

    return NULL;
}

int main() {
    int num_threads = 5;
    int data[num_threads];

    // Initialize data for threads
    int range = 100;
    int step = range / num_threads;
    for (int i = 0; i < num_threads; i++) {
        data[i] = i * step;
    }

    // Create and start threads
    create_threads(num_threads, data);

    // Print the sum of all numbers
    printf("Sum of all numbers: %d\n", sum);

    return 0;
}