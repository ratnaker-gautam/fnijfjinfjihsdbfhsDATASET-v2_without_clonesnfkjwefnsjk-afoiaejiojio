//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_NUMBER 100

// Thread data structure to hold thread IDs and their respective sums
typedef struct {
    int thread_id;
    int start_range;
    int end_range;
    int sum;
} ThreadData;

// Function executed by each thread to calculate the sum of numbers in a range
void* calculate_sum(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    data->sum = 0;

    for (int i = data->start_range; i <= data->end_range; i++) {
        data->sum += i;
    }

    printf("Thread %d: Sum of numbers from %d to %d is %d\n", 
           data->thread_id, 
           data->start_range, 
           data->end_range, 
           data->sum);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int ranges[NUM_THREADS][2];
    int range_size = MAX_NUMBER / NUM_THREADS;

    // Create thread ranges
    for (int i = 0; i < NUM_THREADS; i++) {
        ranges[i][0] = (i * range_size) + 1; // Start from 1
        ranges[i][1] = (i + 1) * range_size; // End range
        if (i == NUM_THREADS - 1) {
            ranges[i][1] = MAX_NUMBER; // Make sure the last thread covers all numbers
        }
    }

    // Create threads to calculate sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].start_range = ranges[i][0];
        thread_data[i].end_range = ranges[i][1];

        int rc = pthread_create(&threads[i], NULL, calculate_sum, (void*) &thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            exit(-1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed successfully.\n");

    // Calculate total sum of all threads
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += thread_data[i].sum;
    }

    printf("Total sum from 1 to %d is: %d\n", MAX_NUMBER, total_sum);
    
    return 0;
}