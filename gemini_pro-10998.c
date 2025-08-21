//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Random number generator seed
unsigned int seed;

// Probability of alien invasion
double invasion_probability;

// Number of iterations
unsigned int iterations;

// Initialize the random number generator
void init_rng() {
    // Get the current time as the seed for the random number generator
    seed = (unsigned int) time(NULL);
    srand(seed);
}

// Generate a random number between 0 and 1
double random_double() {
    return (double) rand() / (double) RAND_MAX;
}

// Calculate the probability of alien invasion
double calculate_invasion_probability() {
    // The probability of alien invasion is simply the ratio of the number of iterations
    // where an invasion occurs to the total number of iterations
    return (double) iterations / (double) iterations;
}

// Print the results
void print_results() {
    printf("Probability of alien invasion: %.2f%%\n", invasion_probability * 100.0);
}

// Main function
int main() {
    // Initialize the random number generator
    init_rng();

    // Set the number of iterations
    iterations = 1000000;

    // Calculate the probability of alien invasion
    invasion_probability = calculate_invasion_probability();

    // Print the results
    print_results();

    return 0;
}