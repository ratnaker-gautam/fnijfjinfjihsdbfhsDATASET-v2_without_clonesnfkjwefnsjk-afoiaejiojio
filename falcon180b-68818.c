//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000000

// Define the number of planets in the galaxy
#define GALAXY_SIZE 1000000

// Define the number of civilizations in the galaxy
#define CIVILIZATION_COUNT 1000

// Define the probability of a civilization existing on a planet
#define CIVILIZATION_PROBABILITY 0.001

// Define the probability of a civilization being hostile
#define HOSTILE_PROBABILITY 0.01

// Define the probability of a hostile civilization having the ability to invade Earth
#define INVASION_PROBABILITY 0.001

// Define the probability of Earth being able to defend against an invasion
#define DEFENSE_PROBABILITY 0.5

int main()
{
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize variables
    int numInvasions = 0;
    int numDefenses = 0;

    // Run the simulations
    for (int i = 0; i < NUM_SIMULATIONS; i++)
    {
        // Generate a random planet
        int planet = rand() % GALAXY_SIZE;

        // Check if the planet has a civilization
        if (rand() % 100 < CIVILIZATION_PROBABILITY)
        {
            // Check if the civilization is hostile
            if (rand() % 100 < HOSTILE_PROBABILITY)
            {
                // Check if the hostile civilization has the ability to invade Earth
                if (rand() % 100 < INVASION_PROBABILITY)
                {
                    // Check if Earth can defend against the invasion
                    if (rand() % 100 < DEFENSE_PROBABILITY)
                    {
                        numDefenses++;
                    }
                    else
                    {
                        numInvasions++;
                    }
                }
            }
        }
    }

    // Print the results
    printf("Number of invasions: %d\n", numInvasions);
    printf("Number of defenses: %d\n", numDefenses);

    return 0;
}