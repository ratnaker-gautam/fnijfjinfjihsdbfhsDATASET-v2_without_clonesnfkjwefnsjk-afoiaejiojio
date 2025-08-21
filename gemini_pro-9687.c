//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the probability ranges for each factor
#define PROB_TECH_ADVANCE_LOW 0.1
#define PROB_TECH_ADVANCE_HIGH 0.5
#define PROB_SPACE_TRAVEL_LOW 0.05
#define PROB_SPACE_TRAVEL_HIGH 0.25
#define PROB_ALIEN_LIFE_LOW 0.01
#define PROB_ALIEN_LIFE_HIGH 0.1
#define PROB_HOSTILE_INTENTIONS_LOW 0.001
#define PROB_HOSTILE_INTENTIONS_HIGH 0.01

// Define the number of simulations to run
#define NUM_SIMULATIONS 10000

// Generate a random number between 0 and 1
double rand_double() {
    return (double)rand() / (double)RAND_MAX;
}

// Calculate the probability of an alien invasion based on the given factors
double calculate_invasion_probability(double tech_advance, double space_travel, double alien_life, double hostile_intentions) {
    return tech_advance * space_travel * alien_life * hostile_intentions;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Run the simulations
    double invasion_probability = 0;
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        // Generate the random factors
        double tech_advance = PROB_TECH_ADVANCE_LOW + rand_double() * (PROB_TECH_ADVANCE_HIGH - PROB_TECH_ADVANCE_LOW);
        double space_travel = PROB_SPACE_TRAVEL_LOW + rand_double() * (PROB_SPACE_TRAVEL_HIGH - PROB_SPACE_TRAVEL_LOW);
        double alien_life = PROB_ALIEN_LIFE_LOW + rand_double() * (PROB_ALIEN_LIFE_HIGH - PROB_ALIEN_LIFE_LOW);
        double hostile_intentions = PROB_HOSTILE_INTENTIONS_LOW + rand_double() * (PROB_HOSTILE_INTENTIONS_HIGH - PROB_HOSTILE_INTENTIONS_LOW);

        // Calculate the invasion probability for this simulation
        invasion_probability += calculate_invasion_probability(tech_advance, space_travel, alien_life, hostile_intentions);
    }

    // Calculate the average invasion probability
    invasion_probability /= NUM_SIMULATIONS;

    // Print the results
    printf("Based on %d simulations, the average probability of an alien invasion is %.2f%%\n", NUM_SIMULATIONS, invasion_probability * 100);

    return 0;
}