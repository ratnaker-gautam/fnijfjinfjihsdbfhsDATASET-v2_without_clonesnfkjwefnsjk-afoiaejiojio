//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the probability of an alien invasion
#define PROBABILITY_OF_INVASION 0.000001

// Function to generate a random number between 0 and 1
double generate_random_number() {
    return (double)rand() / (double)RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_invasion() {
    // Generate a random number between 0 and 1
    double random_number = generate_random_number();

    // Check if the random number is less than the probability of invasion
    if (random_number < PROBABILITY_OF_INVASION) {
        // If the random number is less than the probability of invasion, return 1
        return 1;
    } else {
        // If the random number is not less than the probability of invasion, return 0
        return 0;
    }
}

// Function to calculate the probability of an alien invasion
double calculate_probability_of_invasion() {
    // Initialize the number of invasions to 0
    int num_invasions = 0;

    // Run the simulation NUM_SIMULATIONS times
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        // Simulate an alien invasion
        int invasion = simulate_invasion();

        // Increment the number of invasions if the invasion was successful
        if (invasion) {
            num_invasions++;
        }
    }

    // Calculate the probability of invasion
    double probability_of_invasion = (double)num_invasions / (double)NUM_SIMULATIONS;

    // Return the probability of invasion
    return probability_of_invasion;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Calculate the probability of an alien invasion
    double probability_of_invasion = calculate_probability_of_invasion();

    // Print the probability of an alien invasion
    printf("The probability of an alien invasion is %f\n", probability_of_invasion);

    return 0;
}