//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 1000000

// Function to simulate a post-apocalyptic scenario that computes survival chances
void simulate_survival_chances(int *results, int size) {
    srand(time(NULL)); // Seed for randomness based on current time
    for (int i = 0; i < size; i++) {
        // 50% chance to survive an encounter in a wasteland
        results[i] = (rand() % 2) ? 1 : 0; // 1 for survive, 0 for not survive
    }
}

// Function to display results of simulations and benchmark the duration
void display_results(int *results, int size) {
    int survived = 0;
    for (int i = 0; i < size; i++) {
        survived += results[i];
    }
    
    printf("Total Survived: %d\n", survived);
    printf("Total Encounters: %d\n", size);
    printf("Survival Rate: %.2f%%\n", (survived / (float)size) * 100);
}

int main() {
    // Allocate space for results
    int *results = (int *)malloc(NUM_SAMPLES * sizeof(int));
    if (results == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    // Start the apocalypse simulation
    clock_t start_time = clock(); // Start timing
    simulate_survival_chances(results, NUM_SAMPLES);
    clock_t end_time = clock();   // End timing

    // Display survival results
    display_results(results, NUM_SAMPLES);

    // Calculate time taken
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken for simulation: %f seconds\n", time_taken);

    // Clean up
    free(results);
    return 0;
}