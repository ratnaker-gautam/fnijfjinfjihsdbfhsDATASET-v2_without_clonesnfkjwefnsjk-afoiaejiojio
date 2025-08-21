//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUMBERS 1000

// Struct to hold data for each thread
typedef struct {
    int start;
    int end;
} thread_data_t;

// Function for each thread to execute
void *sum_even_numbers(void *arg) {
    int sum = 0;
    int i;
    thread_data_t *data = (thread_data_t *) arg;

    // Loop through the range of numbers assigned to this thread
    for (i = data->start; i <= data->end; i++) {
        // If the number is even, add it to the sum
        if (i % 2 == 0) {
            sum += i;
        }
    }

    // Return the sum calculated by this thread
    return (void *) sum;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, num_threads = NUM_THREADS;
    int max_numbers = MAX_NUMBERS;
    int range, remainder;
    thread_data_t data[NUM_THREADS];

    // Initialize data for each thread
    for (i = 0; i < num_threads; i++) {
        data[i].start = i * (max_numbers / num_threads) + 1;
        data[i].end = (i == num_threads - 1)? max_numbers : data[i].start + (max_numbers / num_threads) - 1;
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_even_numbers, &data[i]);
    }

    // Join threads and print results
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **)&data[i].start);
        printf("Thread %d calculated the sum of even numbers from %d to %d: %d\n", i+1, data[i].start, data[i].end, *(int *) data[i].start);
    }

    return 0;
}