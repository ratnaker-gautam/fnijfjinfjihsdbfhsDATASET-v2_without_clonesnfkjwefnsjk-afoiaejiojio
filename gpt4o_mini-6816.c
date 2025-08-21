//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_SIMULATIONS 5
#define NUM_SAMPLES 10000

// Shared data structure for simulation results
typedef struct {
    double odds; // probability of invasion
    pthread_mutex_t mutex; // mutex for protecting shared data
} SimulationData;

void *simulate_invasion(void *arg) {
    SimulationData *data = (SimulationData *)arg;
    double sample_sum = 0.0;

    // Seed random number generator
    srand(time(NULL) ^ pthread_self());

    for (int i = 0; i < NUM_SAMPLES; i++) {
        double sample = (rand() % 100) / 100.0; // generate random number between 0 and 1
        sample_sum += sample;
        usleep(10); // introduce slight delay for asynchronous effect
    }

    double average = sample_sum / NUM_SAMPLES;

    // Locking shared data to update odds
    pthread_mutex_lock(&data->mutex);
    data->odds += average; // accumulate average for this simulation
    pthread_mutex_unlock(&data->mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_SIMULATIONS];
    SimulationData data;
    data.odds = 0.0;
    pthread_mutex_init(&data.mutex, NULL);

    printf("Starting Alien Invasion Probability Simulations...\n");

    // Create simulation threads
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        pthread_create(&threads[i], NULL, simulate_invasion, &data);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate average odds based on the results of all simulations
    double invasion_probability = data.odds / NUM_SIMULATIONS;

    // Clean up
    pthread_mutex_destroy(&data.mutex);

    printf("Estimated Alien Invasion Probability: %.2f%%\n", invasion_probability * 100);
    
    return 0;
}