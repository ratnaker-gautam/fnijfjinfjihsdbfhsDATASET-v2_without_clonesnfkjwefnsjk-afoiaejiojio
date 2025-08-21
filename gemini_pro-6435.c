//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the constants used in the program
#define NUM_PLANETS 1000000000
#define PROB_LIFE 0.5
#define PROB_INTELLIGENCE 0.1
#define PROB_TECHNOLOGY 0.01
#define PROB_HOSTILE 0.001

// Define the structure used to store the data for each planet
typedef struct {
    int hasLife;
    int hasIntelligence;
    int hasTechnology;
    int isHostile;
} Planet;

// Define the function to generate a random number between 0 and 1
double rand01() {
    return (double)rand() / (double)RAND_MAX;
}

// Define the function to initialize the data for each planet
void initializePlanet(Planet *planet) {
    // Generate a random number to determine if the planet has life
    planet->hasLife = (rand01() < PROB_LIFE);

    // If the planet has life, generate a random number to determine if it has intelligence
    if (planet->hasLife) {
        planet->hasIntelligence = (rand01() < PROB_INTELLIGENCE);
    }

    // If the planet has intelligence, generate a random number to determine if it has technology
    if (planet->hasIntelligence) {
        planet->hasTechnology = (rand01() < PROB_TECHNOLOGY);
    }

    // If the planet has technology, generate a random number to determine if it is hostile
    if (planet->hasTechnology) {
        planet->isHostile = (rand01() < PROB_HOSTILE);
    }
}

// Define the function to calculate the probability of an alien invasion
double calculateInvasionProbability(Planet *planets, int numPlanets) {
    // Initialize the invasion probability to 0
    double invasionProbability = 0;

    // Iterate over each planet
    for (int i = 0; i < numPlanets; i++) {
        // If the planet is hostile, then increase the invasion probability
        if (planets[i].isHostile) {
            invasionProbability += 1.0 / numPlanets;
        }
    }

    // Return the invasion probability
    return invasionProbability;
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of planets
    Planet planets[NUM_PLANETS];

    // Initialize the data for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        initializePlanet(&planets[i]);
    }

    // Calculate the probability of an alien invasion
    double invasionProbability = calculateInvasionProbability(planets, NUM_PLANETS);

    // Print the invasion probability
    printf("The probability of an alien invasion is %f\n", invasionProbability);

    // Return 0 to indicate success
    return 0;
}