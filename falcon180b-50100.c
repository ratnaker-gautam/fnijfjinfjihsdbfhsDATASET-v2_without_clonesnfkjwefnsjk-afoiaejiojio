//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 100000

// Define the number of planets in the galaxy
#define NUM_PLANETS 10000000

// Define the maximum number of attempts to find an intelligent planet
#define MAX_ATTEMPTS 1000000

// Function to generate a random number between min and max (inclusive)
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to determine if a planet is intelligent
int is_intelligent(int planet_index) {
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int random_number = rand_range(1, 100);
        if (random_number == 42) {
            return 1;
        }
        attempts++;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    // Initialize variables
    int num_intelligent_planets = 0;
    int num_attempts = 0;

    // Run the simulations
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        int planet_index = rand_range(0, NUM_PLANETS - 1);
        num_attempts = 0;
        while (num_attempts < MAX_ATTEMPTS) {
            if (is_intelligent(planet_index)) {
                num_intelligent_planets++;
                break;
            }
            num_attempts++;
        }
    }

    // Print the results
    printf("Out of %d simulations, we found %d intelligent planets.\n", NUM_SIMULATIONS, num_intelligent_planets);
    printf("The probability of finding an intelligent planet is %.2f%%\n", (double)num_intelligent_planets / NUM_SIMULATIONS * 100);

    return 0;
}