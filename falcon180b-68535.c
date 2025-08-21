//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 100000

// Define the number of aliens per simulation
#define NUM_ALIENS 100

// Define the probability of an alien invasion
#define INVASION_PROBABILITY 0.01

int main() {
    int i, j;
    int num_invasions = 0;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Run the simulations
    for (i = 0; i < NUM_SIMULATIONS; i++) {
        // Create the aliens
        int aliens[NUM_ALIENS];
        for (j = 0; j < NUM_ALIENS; j++) {
            aliens[j] = rand() % 2; // 0 for no invasion, 1 for invasion
        }

        // Check if any of the aliens are invading
        int is_invasion = 0;
        for (j = 0; j < NUM_ALIENS; j++) {
            if (aliens[j] == 1) {
                is_invasion = 1;
                break;
            }
        }

        // Increment the number of invasions if there is one
        if (is_invasion) {
            num_invasions++;
        }
    }

    // Calculate the probability of an alien invasion
    double invasion_probability = ((double) num_invasions / NUM_SIMULATIONS) * 100;

    // Print the results
    printf("Number of simulations: %d\n", NUM_SIMULATIONS);
    printf("Number of aliens per simulation: %d\n", NUM_ALIENS);
    printf("Probability of an alien invasion: %.2f%%\n", INVASION_PROBABILITY * 100);
    printf("Simulated probability of an alien invasion: %.2f%%\n", invasion_probability);

    return 0;
}