//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of planets in the Milky Way galaxy
#define NUM_PLANETS 1000000000000

// Define the probability of life on a planet
#define PROB_LIFE 0.1

// Define the probability of an alien civilization developing space travel
#define PROB_SPACE_TRAVEL 0.01

// Define the probability of an alien civilization invading Earth
#define PROB_INVASION 0.001

// Define the number of years in a century
#define YEARS_PER_CENTURY 100

// Calculate the probability of an alien invasion within the next century
double calculate_invasion_probability() {
    // Calculate the probability of life on a planet
    double prob_life = PROB_LIFE;

    // Calculate the probability of an alien civilization developing space travel
    double prob_space_travel = PROB_SPACE_TRAVEL;

    // Calculate the probability of an alien civilization invading Earth
    double prob_invasion = PROB_INVASION;

    // Calculate the probability of an alien invasion within the next century
    double prob_invasion_within_century = 1 - pow((1 - prob_life) * (1 - prob_space_travel) * (1 - prob_invasion), YEARS_PER_CENTURY);

    return prob_invasion_within_century;
}

// Print the probability of an alien invasion within the next century
void print_invasion_probability(double prob_invasion_within_century) {
    printf("The probability of an alien invasion within the next century is: %f\n", prob_invasion_within_century);
}

// Main function
int main() {
    // Calculate the probability of an alien invasion within the next century
    double prob_invasion_within_century = calculate_invasion_probability();

    // Print the probability of an alien invasion within the next century
    print_invasion_probability(prob_invasion_within_century);

    return 0;
}