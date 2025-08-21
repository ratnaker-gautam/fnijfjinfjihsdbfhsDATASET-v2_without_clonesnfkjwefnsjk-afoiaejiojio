//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_SAMPLES 1000000
#define NUM_THREADS 4

typedef struct {
    int thread_id;
    int *data;
    long start_index;
    long end_index;
    double mean;
    double variance;
} ThreadData;

void* calculate_statistics(void* arg) {
    ThreadData *thread_data = (ThreadData*)arg;
    double sum = 0.0;
    double square_sum = 0.0;
    long count = thread_data->end_index - thread_data->start_index + 1;

    for (long i = thread_data->start_index; i <= thread_data->end_index; i++) {
        sum += thread_data->data[i];
        square_sum += thread_data->data[i] * thread_data->data[i];
    }
    
    // Set the mean and variance
    thread_data->mean = sum / count;
    thread_data->variance = (square_sum / count) - (thread_data->mean * thread_data->mean);
    
    return NULL;
}

int main() {
    srand(time(NULL));
    int *data = (int*)malloc(NUM_SAMPLES * sizeof(int));
    if (!data) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    // Fill the data array with random integers
    for (int i = 0; i < NUM_SAMPLES; i++) {
        data[i] = rand() % 1000; // Random integers between 0 and 999
    }
    
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long samples_per_thread = NUM_SAMPLES / NUM_THREADS;

    // Create and run threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].data = data;
        thread_data[i].start_index = i * samples_per_thread;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = NUM_SAMPLES - 1; // Last thread handles remaining samples
        } else {
            thread_data[i].end_index = (i + 1) * samples_per_thread - 1;
        }
        pthread_create(&threads[i], NULL, calculate_statistics, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    double total_mean = 0.0;
    double total_variance = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_mean += thread_data[i].mean;
        total_variance += thread_data[i].variance; // Individual variances, needs adjustment by thread count
    }

    // Calculate overall statistics
    total_mean /= NUM_THREADS;
    total_variance /= NUM_THREADS;
    
    printf("Mean: %.2f\n", total_mean);
    printf("Variance: %.2f\n", total_variance);

    free(data);
    return 0;
}