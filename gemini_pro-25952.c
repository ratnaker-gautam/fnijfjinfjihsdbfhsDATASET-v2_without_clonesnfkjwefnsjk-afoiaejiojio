//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the random number generator
void init_rand() {
    srand(time(NULL));
}

// Generate a random number between min and max
int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Calculate the probability of an alien invasion
double calc_invasion_prob() {
    // Set the parameters for the calculation
    const int num_planets = 1000000;  // Number of planets in the galaxy
    const int num_aliens = 1000;    // Number of alien civilizations
    const double invasion_chance = 0.01;  // Chance of an alien civilization invading a planet

    // Calculate the probability of an alien invasion
    double prob = 1.0 - pow(1.0 - invasion_chance, num_aliens * num_planets);

    // Return the probability
    return prob;
}

// Print the results of the calculation
void print_results(double prob) {
    // Print the probability as a percentage
    printf("The probability of an alien invasion is: %.2f%%\n", prob * 100.0);

    // Print a happy message
    printf("Don't worry, the probability is pretty low!\n");
}

// Main function
int main() {
    // Initialize the random number generator
    init_rand();

    // Calculate the probability of an alien invasion
    double prob = calc_invasion_prob();

    // Print the results of the calculation
    print_results(prob);

    return 0;
}