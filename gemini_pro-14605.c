//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN_PROBABILITY 0.0
#define MAX_PROBABILITY 1.0

// Function to calculate the probability of an alien invasion
double calculateAlienInvasionProbability(double distanceToClosestStar, double alienIntelligenceLevel, double humanTechnologicalAdvancement) {
    // Calculate the probability of an alien invasion using the following formula:
    // Probability of alien invasion = (distance to closest star)^-2 * (alien intelligence level)^3 * (human technological advancement)
    double probabilityOfAlienInvasion = pow(distanceToClosestStar, -2) * pow(alienIntelligenceLevel, 3) * humanTechnologicalAdvancement;

    // Ensure that the probability is within the valid range
    if (probabilityOfAlienInvasion < MIN_PROBABILITY) {
        probabilityOfAlienInvasion = MIN_PROBABILITY;
    } else if (probabilityOfAlienInvasion > MAX_PROBABILITY) {
        probabilityOfAlienInvasion = MAX_PROBABILITY;
    }

    return probabilityOfAlienInvasion;
}

// Function to get user input
void getUserInput(double *distanceToClosestStar, double *alienIntelligenceLevel, double *humanTechnologicalAdvancement) {
    printf("Enter the distance to the closest star in light-years: ");
    scanf("%lf", distanceToClosestStar);

    printf("Enter the alien intelligence level on a scale of 0 to 1: ");
    scanf("%lf", alienIntelligenceLevel);

    printf("Enter the human technological advancement on a scale of 0 to 1: ");
    scanf("%lf", humanTechnologicalAdvancement);
}

// Function to print the results
void printResults(double probabilityOfAlienInvasion) {
    printf("The probability of an alien invasion is: %.2f%%\n", probabilityOfAlienInvasion * 100);
}

int main() {
    // Declare variables
    double distanceToClosestStar;
    double alienIntelligenceLevel;
    double humanTechnologicalAdvancement;
    double probabilityOfAlienInvasion;

    // Get user input
    getUserInput(&distanceToClosestStar, &alienIntelligenceLevel, &humanTechnologicalAdvancement);

    // Calculate the probability of an alien invasion
    probabilityOfAlienInvasion = calculateAlienInvasionProbability(distanceToClosestStar, alienIntelligenceLevel, humanTechnologicalAdvancement);

    // Print the results
    printResults(probabilityOfAlienInvasion);

    return 0;
}