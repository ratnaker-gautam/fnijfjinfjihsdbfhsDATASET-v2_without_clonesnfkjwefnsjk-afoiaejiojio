//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 100
#define MAX_ALIENS 100
#define MAX_YEARS 1000
#define MAX_DISTANCE 10000
#define MAX_POPULATION 1000000

// Planet structure
typedef struct {
    int distance;
    int population;
} Planet;

// Alien structure
typedef struct {
    int distance;
    int population;
} Alien;

// Planet data
Planet planets[MAX_PLANETS];
int numPlanets = 0;

// Alien data
Alien aliens[MAX_ALIENS];
int numAliens = 0;

// Simulation data
int numYears = 0;
int numInvasions = 0;

// Function prototypes
void initializePlanets();
void initializeAliens();
void simulate();
void printResults();

int main() {
    srand(time(NULL));
    initializePlanets();
    initializeAliens();
    simulate();
    printResults();
    return 0;
}

// Initializes the planets
void initializePlanets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].distance = rand() % MAX_DISTANCE;
        planets[i].population = rand() % MAX_POPULATION;
    }
}

// Initializes the aliens
void initializeAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].distance = rand() % MAX_DISTANCE;
        aliens[i].population = rand() % MAX_POPULATION;
    }
}

// Simulates the invasion
void simulate() {
    for (int i = 0; i < MAX_YEARS; i++) {
        for (int j = 0; j < numPlanets; j++) {
            for (int k = 0; k < numAliens; k++) {
                if (planets[j].distance == aliens[k].distance) {
                    if (planets[j].population < aliens[k].population) {
                        numInvasions++;
                        planets[j].population = 0;
                    }
                }
            }
        }
        numYears++;
    }
}

// Prints the results
void printResults() {
    printf("Simulation complete!\n");
    printf("Number of invasions: %d\n", numInvasions);
    printf("Invasion probability: %.2f%%\n", (float)numInvasions / (MAX_YEARS * numPlanets * numAliens) * 100);
}