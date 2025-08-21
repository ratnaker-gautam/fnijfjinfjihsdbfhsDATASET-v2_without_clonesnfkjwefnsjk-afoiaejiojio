//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CIVS 1000
#define NUM_INVADERS 100
#define NUM_YEARS 50
#define INVADER_STRENGTH 10
#define CIV_STRENGTH 1
#define PROBABILITY_THRESHOLD 0.5

int main() {
    srand(time(NULL));

    int numCivs = NUM_CIVS;
    int numInvaders = NUM_INVADERS;
    int numYears = NUM_YEARS;
    int invaderStrength = INVADER_STRENGTH;
    int civStrength = CIV_STRENGTH;
    double probabilityThreshold = PROBABILITY_THRESHOLD;

    int numSurvivingCivs = 0;
    double probabilityOfInvasion = (double)invaderStrength / (invaderStrength + numCivs * civStrength);

    printf("Alien Invasion Probability Calculator\n");
    printf("Number of Civilizations: %d\n", numCivs);
    printf("Number of Invaders: %d\n", numInvaders);
    printf("Number of Years: %d\n", numYears);
    printf("Invader Strength: %d\n", invaderStrength);
    printf("Civilization Strength: %d\n", civStrength);
    printf("Probability Threshold: %.2f\n", probabilityThreshold);

    for (int i = 0; i < numYears; i++) {
        int numAttacks = rand() % numInvaders + 1;
        int numDefenses = rand() % numCivs + 1;

        if (numAttacks > numDefenses) {
            numSurvivingCivs--;
        }
    }

    double invasionProbability = (double)numSurvivingCivs / numCivs;

    if (invasionProbability >= probabilityThreshold) {
        printf("Civilizations survive the invasion with a probability of %.2f%%\n", invasionProbability * 100);
    } else {
        printf("Civilizations do not survive the invasion with a probability of %.2f%%\n", (1 - invasionProbability) * 100);
    }

    return 0;
}