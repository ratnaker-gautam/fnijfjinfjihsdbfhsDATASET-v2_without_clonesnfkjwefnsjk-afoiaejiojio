//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of times the simulation will be run
#define NUM_SIMULATIONS 10000

// Define the number of planets in the galaxy
#define GALAXY_SIZE 1000000

// Define the probability of a planet being inhabited
#define INHABITED_PLANET_PROBABILITY 0.01

// Define the probability of aliens invading Earth given they exist
#define ALIEN_INVASION_PROBABILITY 0.5

// Function to generate a random number between 0 and 1
double generateRandomNumber() {
    return rand() / (double) RAND_MAX;
}

// Function to simulate an alien invasion
int simulateAlienInvasion() {
    // Generate a random number to determine if the planet is inhabited
    double isInhabited = generateRandomNumber();
    if (isInhabited > INHABITED_PLANET_PROBABILITY) {
        return 0; // Planet is not inhabited, no invasion possible
    }

    // Generate a random number to determine if aliens invade Earth
    double willInvade = generateRandomNumber();
    if (willInvade > ALIEN_INVASION_PROBABILITY) {
        return 0; // Aliens do not invade Earth
    }

    return 1; // Aliens invade Earth
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Run the simulation multiple times and count the number of alien invasions
    int numInvasions = 0;
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        if (simulateAlienInvasion()) {
            numInvasions++;
        }
    }

    // Calculate and print the probability of an alien invasion
    double invasionProbability = (double) numInvasions / NUM_SIMULATIONS;
    printf("The probability of an alien invasion is: %.2f%%\n", invasionProbability * 100);

    return 0;
}