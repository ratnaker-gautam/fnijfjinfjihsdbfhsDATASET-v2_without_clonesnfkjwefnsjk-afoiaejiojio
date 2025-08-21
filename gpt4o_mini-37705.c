//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_SAMPLES 1000000

// Structure to pass data to threads
typedef struct {
    long samples;
    long inside_circle;
} ThreadData;

// Function to calculate the number of points inside the unit circle
void* MonteCarloPi(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long count = 0;
    
    unsigned int seed = time(NULL) ^ pthread_self(); // unique seed per thread
    for (long i = 0; i < data->samples; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX;
        double y = (double)rand_r(&seed) / RAND_MAX;
        if (x * x + y * y <= 1) {
            count++;
        }
    }
    
    data->inside_circle = count;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    long total_samples_per_thread = NUM_SAMPLES / NUM_THREADS;
    
    // Initialize threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].samples = total_samples_per_thread;
        thread_data[i].inside_circle = 0;
        pthread_create(&threads[i], NULL, MonteCarloPi, (void*)&thread_data[i]);
    }
    
    // Wait for threads to finish
    long total_inside_circle = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_inside_circle += thread_data[i].inside_circle;
    }
    
    // Estimate the value of Pi
    double pi_estimate = (4.0 * total_inside_circle) / NUM_SAMPLES;
    
    // Output result
    printf("Estimated value of Pi with %ld samples: %.10f\n", NUM_SAMPLES, pi_estimate);
    
    // Calculate the standard deviation
    double variance = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        variance += pow(thread_data[i].inside_circle - (total_inside_circle / NUM_THREADS), 2);
    }
    variance /= NUM_THREADS;
    double stddev = sqrt(variance);
    
    printf("Standard deviation of inside circle counts: %.10f\n", stddev);
    
    return 0;
}