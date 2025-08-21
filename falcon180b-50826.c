//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of planets in the galaxy
#define GALAXY_SIZE 1000000

// Define the number of planets that can support life
#define HABITABLE_PLANETS 100

// Define the number of planets that have intelligent life
#define INTELLIGENT_PLANETS 10

// Define the number of planets that have hostile intelligent life
#define HOSTILE_PLANETS 1

// Define the number of years to simulate
#define SIMULATION_YEARS 100

int main() {
    srand(time(NULL));

    int galaxy[GALAXY_SIZE];

    // Initialize the galaxy with random planets
    for (int i = 0; i < GALAXY_SIZE; i++) {
        galaxy[i] = rand() % 3;
    }

    int habitablePlanets = 0;
    int intelligentPlanets = 0;
    int hostilePlanets = 0;

    // Count the number of habitable, intelligent, and hostile planets
    for (int i = 0; i < GALAXY_SIZE; i++) {
        if (galaxy[i] == 1) {
            habitablePlanets++;
        }
        if (galaxy[i] == 2) {
            intelligentPlanets++;
        }
        if (galaxy[i] == 3) {
            hostilePlanets++;
        }
    }

    float invasionProbability = (float)hostilePlanets / habitablePlanets;

    printf("There are %d habitable planets in the galaxy.\n", habitablePlanets);
    printf("There are %d intelligent civilizations in the galaxy.\n", intelligentPlanets);
    printf("There are %d hostile civilizations in the galaxy.\n", hostilePlanets);
    printf("The probability of an alien invasion is %.2f%%\n", invasionProbability * 100.0f);

    return 0;
}