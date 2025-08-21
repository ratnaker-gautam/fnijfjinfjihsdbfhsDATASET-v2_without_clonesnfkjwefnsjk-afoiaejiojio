//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define SIMULATIONS 1000000

// Define the number of years to simulate
#define YEARS 100

// Define the number of planets to simulate
#define PLANETS 1000000

// Define the number of potentially habitable planets
#define HABITABLE_PLANETS 100

// Define the number of years to consider a planet potentially habitable
#define HABITABLE_YEARS 10

int main() {
    srand(time(NULL));

    // Initialize variables
    int invasions = 0;
    int years_simulated = 0;

    // Loop through the simulations
    for (int i = 0; i < SIMULATIONS; i++) {
        // Loop through the years
        for (int j = 0; j < YEARS; j++) {
            // Loop through the planets
            for (int k = 0; k < PLANETS; k++) {
                // Check if the planet is potentially habitable
                if (k < HABITABLE_PLANETS) {
                    // Check if an invasion has occurred within the past 10 years
                    if (years_simulated - k < HABITABLE_YEARS) {
                        invasions++;
                    }
                }
            }
            // Increment the years simulated
            years_simulated++;
        }
    }

    // Calculate the probability of an alien invasion
    double probability = ((double)invasions / (SIMULATIONS * YEARS * PLANETS)) * 100;

    // Print the results
    printf("After %d simulations, the probability of an alien invasion is %.2f%%\n", SIMULATIONS, probability);

    return 0;
}