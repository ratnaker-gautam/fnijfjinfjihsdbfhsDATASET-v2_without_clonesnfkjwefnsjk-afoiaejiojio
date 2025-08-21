//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 10

// Define the stack size for each thread
#define STACK_SIZE 1024

// Define the structure for passing data to threads
struct thread_data {
    int id;
    int count;
};

// Function to be executed by each thread
void *count_even_numbers(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int count = 0;

    // Loop through the numbers and count even numbers
    for (int i = 0; i < 1000000; i++) {
        if (i % 2 == 0) {
            count++;
        }
    }

    // Print the thread ID and count of even numbers
    printf("Thread %d counted %d even numbers.\n", data->id, count);

    return NULL;
}

// Main function
int main() {
    // Create an array of thread IDs
    pthread_t threads[NUM_THREADS];

    // Create an array of thread data structures
    struct thread_data data[NUM_THREADS];

    // Initialize the thread data structures
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].count = 0;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, count_even_numbers, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}