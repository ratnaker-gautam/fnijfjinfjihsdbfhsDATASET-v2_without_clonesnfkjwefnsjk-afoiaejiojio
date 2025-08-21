//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_INVADERS 100
#define MAX_POPULATION 1000000
#define MAX_LIFESPAN 100
#define MIN_LIFESPAN 1

typedef struct {
    char name[20];
    int population;
    int invaderProximity;
    int probabilityOfInvasion;
} Planet;

Planet planets[MAX_PLANETS];

void initializePlanets() {
    const char *names[MAX_PLANETS] = {
        "Riza", "Kalon", "Zyphos", "Amarok", "Vetrion",
        "Draxon", "Elyndor", "Ashara", "Typhon", "Nexis"
    };
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].population = rand() % MAX_POPULATION + 1; // Random population
        planets[i].invaderProximity = rand() % 100; // Random proximity
        planets[i].probabilityOfInvasion = 0; // Initialize invasion probability
    }
}

void calculateInvasionProbability() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        // Higher population and closer proximity increases chances of invasion
        int baseProbability = planets[i].population / (MAX_POPULATION / 100);
        int proximityImpact = 100 - planets[i].invaderProximity;

        planets[i].probabilityOfInvasion = baseProbability + proximityImpact;
        if (planets[i].probabilityOfInvasion > 100) {
            planets[i].probabilityOfInvasion = 100; // Cap at 100%
        }
    }
}

void simulateInvasion() {
    printf("Invasion Simulation Results:\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        if (rand() % 100 < planets[i].probabilityOfInvasion) {
            printf("Alien invasion on planet %s\n", planets[i].name);
        } else {
            printf("Planet %s is safe from invasion.\n", planets[i].name);
        }
    }
}

void displayPlanetStatistics() {
    printf("Planet Statistics:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet Name: %s\n", planets[i].name);
        printf("Population: %d\n", planets[i].population);
        printf("Invader Proximity: %d\n", planets[i].invaderProximity);
        printf("Invasion Probability: %d%%\n", planets[i].probabilityOfInvasion);
        printf("------------------------------------------------\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializePlanets(); // Initialize planet data
    calculateInvasionProbability(); // Calculate probabilities
    displayPlanetStatistics(); // Display the statistics
    simulateInvasion(); // Run the invasion simulation

    return 0;
}