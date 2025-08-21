//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the probability of an alien invasion as a constant
#define ALIEN_INVASION_PROBABILITY 0.000001

// Define the number of years to simulate
#define YEARS_TO_SIMULATE 10000

// Define the maximum number of aliens that can invade in a year
#define MAX_ALIENS_PER_YEAR 1000000

// Declare the function to simulate an alien invasion
int simulate_alien_invasion(void);

// Declare the function to calculate the probability of an alien invasion
double calculate_alien_invasion_probability(int years_to_simulate);

// Main function
int main(void) {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate an alien invasion
    int num_invasions = simulate_alien_invasion();

    // Calculate the probability of an alien invasion
    double probability = calculate_alien_invasion_probability(YEARS_TO_SIMULATE);

    // Print the results
    printf("Number of alien invasions: %d\n", num_invasions);
    printf("Probability of an alien invasion: %.10f\n", probability);

    return 0;
}

// Function to simulate an alien invasion
int simulate_alien_invasion(void) {
    int num_invasions = 0;

    for (int i = 0; i < YEARS_TO_SIMULATE; i++) {
        // Generate a random number between 0 and 1
        double rand_num = (double)rand() / RAND_MAX;

        // If the random number is less than the probability of an alien invasion, then an invasion occurs
        if (rand_num < ALIEN_INVASION_PROBABILITY) {
            num_invasions++;
        }
    }

    return num_invasions;
}

// Function to calculate the probability of an alien invasion
double calculate_alien_invasion_probability(int years_to_simulate) {
    // Calculate the probability of an alien invasion in one year
    double probability_per_year = ALIEN_INVASION_PROBABILITY;

    // Calculate the probability of an alien invasion in the given number of years
    double probability = 1 - pow(1 - probability_per_year, years_to_simulate);

    return probability;
}