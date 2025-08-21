//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 1024

// Structure to hold Wi-Fi signal data
typedef struct {
    int thread_id;
    int signal_strength;
} wifi_signal_data;

// Global variable for running condition
volatile sig_atomic_t running = 1;

// Signal handler to gracefully terminate
void handle_sigint(int sig) {
    running = 0;
}

// Function to simulate fetching signal strength
int get_signal_strength() {
    return rand() % 100 - 50; // Simulate values between -50 and 50
}

// Thread function to analyze Wi-Fi signal
void* analyze_signal(void* arg) {
    wifi_signal_data* data = (wifi_signal_data*)arg;
    while (running) {
        data->signal_strength = get_signal_strength();
        printf("Thread %d: Current Signal Strength = %d dBm\n", data->thread_id, data->signal_strength);
        fflush(stdout);
        sleep(1); // Sleep for a second before next measurement
    }
    return NULL;
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    wifi_signal_data thread_data[NUM_THREADS];

    // Set up signal handling for graceful exit
    signal(SIGINT, handle_sigint);
    
    // Initialize random seed
    srand(time(NULL));

    // Create threads to analyze Wi-Fi signal strength
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1; // Assign thread ID
        if (pthread_create(&threads[i], NULL, analyze_signal, (void*)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    // Main thread waits for a termination signal
    printf("Wi-Fi Signal Strength Analyzer started. Press Ctrl+C to stop.\n");

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup and exit
    printf("\nExiting Wi-Fi Signal Strength Analyzer...\n");
    return 0;
}