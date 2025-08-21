//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

// define the number of planets to simulate
#define PLANET_COUNT 1000000

// define the number of years to simulate
#define YEAR_COUNT 100

// define the probability of a planet being habitable
#define HABITABLE_PROBABILITY 0.01

// define the probability of intelligent life evolving on a habitable planet
#define INTELLIGENT_LIFE_PROBABILITY 0.001

// define the probability of a civilization developing technology capable of space travel
#define SPACE_TRAVEL_PROBABILITY 0.0001

// define the probability of a civilization surviving long enough to discover Earth
#define SURVIVAL_PROBABILITY 0.00001

// define the number of civilizations that would need to exist for Earth to be discovered
#define DISCOVERY_THRESHOLD 100

int main() {
    // initialize random number generator
    srand(time(NULL));

    // simulate each planet
    int habitablePlanets = 0;
    int intelligentLifePlanets = 0;
    int spaceTravelCivilizations = 0;
    int earthDiscoveries = 0;

    for (int i = 0; i < PLANET_COUNT; i++) {
        // determine if the planet is habitable
        if (rand() % 100 < HABITABLE_PROBABILITY) {
            habitablePlanets++;

            // determine if intelligent life evolves on the planet
            if (rand() % 100 < INTELLIGENT_LIFE_PROBABILITY) {
                intelligentLifePlanets++;

                // determine if the civilization develops space travel technology
                if (rand() % 100 < SPACE_TRAVEL_PROBABILITY) {
                    spaceTravelCivilizations++;

                    // determine if the civilization survives long enough to discover Earth
                    if (rand() % 100 < SURVIVAL_PROBABILITY) {
                        earthDiscoveries++;
                    }
                }
            }
        }
    }

    // print the results
    printf("Habitable planets: %d\n", habitablePlanets);
    printf("Planets with intelligent life: %d\n", intelligentLifePlanets);
    printf("Civilizations with space travel technology: %d\n", spaceTravelCivilizations);
    printf("Civilizations that discover Earth: %d\n", earthDiscoveries);

    // determine the probability of Earth being discovered
    double discoveryProbability = (double)earthDiscoveries / PLANET_COUNT;

    // determine the number of civilizations that would need to exist for Earth to be discovered with 99.9% certainty
    int discoveryThreshold = ceil(DISCOVERY_THRESHOLD * discoveryProbability);

    printf("Number of civilizations needed for 99.9% chance of Earth being discovered: %d\n", discoveryThreshold);

    return 0;
}