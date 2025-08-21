//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// A structure to represent an alien invasion
typedef struct {
    int year;
    double probability;
} AlienInvasion;

// A function to calculate the probability of an alien invasion in a given year
double calculateInvasionProbability(int year) {
    // Initialize the probability to 0
    double probability = 0.0;

    // Check if the year is in the range of possible invasion years
    if (year >= 2023 && year <= 2100) {
        // Calculate the probability based on a formula
        probability = (double)(year - 2023) / 77.0;
    }

    // Return the probability
    return probability;
}

// A function to print the results of the invasion probability calculation
void printInvasionProbability(AlienInvasion invasion) {
    // Print the year and the probability
    printf("Year: %d\n", invasion.year);
    printf("Probability: %.2f%%\n", invasion.probability * 100);
}

// A function to generate a random alien invasion
AlienInvasion generateRandomInvasion() {
    // Initialize the invasion
    AlienInvasion invasion;

    // Generate a random year between 2023 and 2100
    invasion.year = 2023 + rand() % 78;

    // Calculate the probability of the invasion
    invasion.probability = calculateInvasionProbability(invasion.year);

    // Return the invasion
    return invasion;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random alien invasion
    AlienInvasion invasion = generateRandomInvasion();

    // Print the results of the invasion probability calculation
    printInvasionProbability(invasion);

    return 0;
}