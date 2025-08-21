//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 0 and 1
double randomNumber() {
    return (double) rand() / RAND_MAX;
}

// Function to calculate the probability of an alien invasion
double alienInvasionProbability(int numAliens, double earthGravity, double alienStrength, double earthPopulation) {
    double totalProbability = 0.0;
    double gravityWeight = (earthGravity - 1.0) / (earthGravity - 1.0);
    double strengthWeight = (alienStrength - 1.0) / (alienStrength - 1.0);
    double populationWeight = (earthPopulation - 1.0) / (earthPopulation - 1.0);

    // Loop through each factor and calculate the weighted probability
    for (int i = 0; i < 3; i++) {
        double factorProbability = 1.0;
        switch (i) {
            case 0:
                factorProbability = gravityWeight * randomNumber();
                break;
            case 1:
                factorProbability = strengthWeight * randomNumber();
                break;
            case 2:
                factorProbability = populationWeight * randomNumber();
                break;
        }
        totalProbability += factorProbability;
    }

    // Calculate the final probability by summing all weighted probabilities
    return totalProbability;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Set the values of the factors
    int numAliens = 100;
    double earthGravity = 9.8;
    double alienStrength = 1.0;
    double earthPopulation = 7.5e9;

    // Calculate the probability of an alien invasion
    double probability = alienInvasionProbability(numAliens, earthGravity, alienStrength, earthPopulation);

    // Output the probability
    printf("The probability of an alien invasion is %.2f\n", probability);

    return 0;
}