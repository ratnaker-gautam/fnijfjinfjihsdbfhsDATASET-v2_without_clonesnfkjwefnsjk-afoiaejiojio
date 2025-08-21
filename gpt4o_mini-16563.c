//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define SAMPLE_SIZE 1000
#define NUM_THREADS 4
#define WINDOW_SIZE 5

double signal[SAMPLE_SIZE];
double filtered_signal[SAMPLE_SIZE];
pthread_mutex_t lock;

void* moving_average_filter(void* args) {
    int thread_id = *((int*)args);
    int samples_per_thread = SAMPLE_SIZE / NUM_THREADS;
    int start_index = thread_id * samples_per_thread;
    int end_index = (thread_id + 1) * samples_per_thread;

    for (int i = start_index; i < end_index; i++) {
        double sum = 0.0;
        int count = 0;

        // Calculate the moving average
        for (int j = -WINDOW_SIZE / 2; j <= WINDOW_SIZE / 2; j++) {
            if ((i + j) >= 0 && (i + j) < SAMPLE_SIZE) {
                sum += signal[i + j];
                count++;
            }
        }
        // Locking the shared resource before updating filtered_signal
        pthread_mutex_lock(&lock);
        filtered_signal[i] = sum / count;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void generate_signal() {
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        signal[i] = (double)(rand() % 101) + sin(i * 0.1); // Simulate a noisy signal
    }
}

void print_signals() {
    printf("Original Signal:\n");
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        printf("%.2f ", signal[i]);
        if ((i + 1) % 25 == 0)
            printf("\n");
    }
    
    printf("\nFiltered Signal:\n");
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        printf("%.2f ", filtered_signal[i]);
        if ((i + 1) % 25 == 0)
            printf("\n");
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Generate signal
    generate_signal();

    // Create threads to process the signal
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, moving_average_filter, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    print_signals();

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}