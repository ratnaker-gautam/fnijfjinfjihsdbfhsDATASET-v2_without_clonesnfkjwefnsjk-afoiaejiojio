//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 50
#define PROBABILITY 0.01
#define INVASION_THRESHOLD 10
#define UNIVERSE_AGE 1000000000.0
#define YEAR 365.25
#define DAY 24.0
#define HOUR 3600.0
#define MINUTE 60.0
#define SECOND 1.0

int main() {
    srand(time(NULL));
    int universe[SIZE][SIZE];
    int numPlanets = 0;
    int numInhabitedPlanets = 0;
    int numInvasions = 0;
    int numYears = 0;
    int i, j;
    double invasionProbability;
    double invasionChance;
    double age;

    // Initialize universe
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            universe[i][j] = 0;
        }
    }

    // Generate random planets
    while (numPlanets < SIZE * SIZE) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (universe[i][j] == 0) {
            universe[i][j] = 1;
            numPlanets++;
        }
    }

    // Add life to random planets
    while (numInhabitedPlanets < numPlanets) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (universe[i][j] == 1) {
            universe[i][j] = 2;
            numInhabitedPlanets++;
        }
    }

    // Simulate invasions
    while (numInvasions < numInhabitedPlanets) {
        numYears++;
        invasionProbability = PROBABILITY * numInhabitedPlanets;
        invasionChance = rand() / (double) RAND_MAX;
        if (invasionChance <= invasionProbability) {
            i = rand() % SIZE;
            j = rand() % SIZE;
            while (universe[i][j] == 0 || universe[i][j] == 3) {
                i = rand() % SIZE;
                j = rand() % SIZE;
            }
            universe[i][j] = 3;
            numInvasions++;
        }
    }

    // Print results
    age = numYears * YEAR;
    printf("After %d years, there have been %d invasions out of %d inhabited planets.\n", numYears, numInvasions, numInhabitedPlanets);
    printf("This represents an invasion rate of %.2f%% per year.\n", (double) numInvasions / numInhabitedPlanets / age * 100.0);
    printf("The probability of an invasion occurring in any given year is %.2f%%.\n", PROBABILITY * 100.0);
    printf("The number of invasions exceeds the invasion threshold of %d.\n", INVASION_THRESHOLD);

    return 0;
}