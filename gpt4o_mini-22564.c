//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define SIMULATIONS_PER_THREAD 250000

typedef struct {
    int thread_id;
    long alien_invasions;
} thread_data;

double calculate_probability(long total_invasions, long total_simulations) {
    return (double) total_invasions / total_simulations;
}

void* simulate_invasions(void* arg) {
    thread_data *data = (thread_data*) arg;
    long invasions = 0;

    for (long i = 0; i < SIMULATIONS_PER_THREAD; i++) {
        // Simulate a random event of alien invasion
        if (rand() % 100 < 5) { // 5% chance of invasion
            invasions++;
        }
    }

    data->alien_invasions = invasions;
    printf("Thread %d completed with %ld invasions.\n", data->thread_id, invasions);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    thread_data thread_data_array[NUM_THREADS];
    long total_invasions = 0;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].thread_id = i;
        thread_data_array[i].alien_invasions = 0;

        int rc = pthread_create(&threads[i], NULL, simulate_invasions, (void*) &thread_data_array[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Wait for threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_invasions += thread_data_array[i].alien_invasions;
    }

    long total_simulations = NUM_THREADS * SIMULATIONS_PER_THREAD;
    double invasion_probability = calculate_probability(total_invasions, total_simulations);
    
    printf("Total Alien Invasions: %ld out of %ld simulations\n", total_invasions, total_simulations);
    printf("Estimated Probability of Alien Invasion: %.2f%%\n", invasion_probability * 100);
    
    return 0;
}