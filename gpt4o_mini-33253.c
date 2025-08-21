//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 10000000

double array[ARRAY_SIZE];
double sum[NUM_THREADS];

void* calculate_sum(void* arg) {
    int thread_id = *((int*)arg);
    long start_index = thread_id * (ARRAY_SIZE / NUM_THREADS);
    long end_index = (thread_id + 1) * (ARRAY_SIZE / NUM_THREADS);
    
    sum[thread_id] = 0.0;
    
    for (long i = start_index; i < end_index; i++) {
        sum[thread_id] += array[i];
    }
    
    pthread_exit(NULL);
}

double generate_random_data() {
    for (long i = 0; i < ARRAY_SIZE; i++) {
        array[i] = (double)(rand() % 100);
    }
}

double calculate_mean() {
    double total_sum = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += sum[i];
    }
    return total_sum / ARRAY_SIZE;
}

int main() {
    srand(time(NULL));
    generate_random_data();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    clock_t start_time, end_time;

    start_time = clock();

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate mean
    double mean = calculate_mean();
    end_time = clock();

    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Mean: %.2f\n", mean);
    printf("Time taken: %f seconds\n", time_spent);

    pthread_exit(NULL);
    return 0;
}