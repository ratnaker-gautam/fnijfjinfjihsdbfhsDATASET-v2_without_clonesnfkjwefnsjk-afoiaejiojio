//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize random seed for pseudo-random number generation
    srand(time(NULL));

    // Define variables
    int numAlienSpaceships = 100;
    int numInvaders = 50;
    int invadersSurvived = 0;

    // Initialize invaders' survival probability
    double survivalProbability = 0.1;

    // Calculate the probability of a single alien spaceship surviving
    double singleSurvivalProbability = survivalProbability;

    // Calculate the probability of a single alien surviving
    double singleAlienSurvivalProbability = survivalProbability * 1.0 / numAlienSpaceships;

    // Calculate the probability of an alien spaceship surviving
    double spaceshipSurvivalProbability = singleSurvivalProbability * numAlienSpaceships;

    // Calculate the probability of an alien surviving
    double alienSurvivalProbability = singleAlienSurvivalProbability * numInvaders;

    // Simulate the invasion
    for (int i = 0; i < numInvaders; i++) {
        double randomNumber = (double) rand() / RAND_MAX;

        // If the random number is less than or equal to the alien survival probability,
        // increment the number of invaders survived
        if (randomNumber <= alienSurvivalProbability) {
            invadersSurvived++;
        }
    }

    // Calculate the survival percentage of invaders
    double survivalPercentage = (double) invadersSurvived / numInvaders * 100;

    // Output the result
    printf("Alien Invasion Probability Calculator\n");
    printf("Number of alien spaceships: %d\n", numAlienSpaceships);
    printf("Number of invaders: %d\n", numInvaders);
    printf("Alien survival probability: %.2f%%\n", survivalProbability * 100);
    printf("Spaceship survival probability: %.2f%%\n", spaceshipSurvivalProbability * 100);
    printf("Alien survival probability: %.2f%%\n", alienSurvivalProbability * 100);
    printf("Number of invaders survived: %d\n", invadersSurvived);
    printf("Survival percentage of invaders: %.2f%%\n", survivalPercentage * 100);

    return 0;
}