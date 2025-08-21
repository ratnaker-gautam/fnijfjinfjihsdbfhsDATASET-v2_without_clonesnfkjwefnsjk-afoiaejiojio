//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 100000

// Define the maximum number of aliens that can appear
#define MAX_ALIENS 100

// Define the probability of an alien appearing
#define ALIEN_PROBABILITY 0.01

// Define the number of humans on Earth
#define NUM_HUMANS 7.8e9

// Define the function for generating a random number
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Define the function for simulating an alien invasion
void simulateInvasion() {
    // Initialize the number of aliens to zero
    int numAliens = 0;

    // Loop through the number of simulations
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        // Generate a random number between 0 and 1
        double randNum = rand() / (double) RAND_MAX;

        // If the random number is less than the probability of an alien appearing, add an alien
        if (randNum < ALIEN_PROBABILITY) {
            numAliens++;
        }
    }

    // Print the results
    printf("In %d simulations, aliens appeared %d times.\n", NUM_SIMULATIONS, numAliens);
}

// Define the main function
int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Simulate an alien invasion
    simulateInvasion();

    // Calculate the probability of an alien invasion
    double invasionProbability = ((double) NUM_SIMULATIONS / (double) NUM_HUMANS) * ALIEN_PROBABILITY;

    // Print the probability of an alien invasion
    printf("The probability of an alien invasion is %.2f%%.\n", invasionProbability * 100);

    return 0;
}