//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 1000
#define MAX_ALIENS 50
#define MAX_YEARS 100
#define INCREMENT_YEAR 10

// function to check if earth is invaded by aliens
int checkInvasion(int population) {
    if (population >= MAX_ALIENS) {
        printf("Earth has been invaded by aliens!\n");
        return 1;
    } else {
        return 0;
    }
}

// function to calculate the probability of alien invasion
double calculateProbability(int population, int year) {
    double probability = ((double) population / MAX_ALIENS) * 100;
    if (probability > 100) {
        probability = 100;
    }
    return probability;
}

// main function
int main() {
    srand(time(0)); // seed the random number generator with current time

    int population = 0;
    int year = 0;

    // initialize the earth with some population
    for (int i = 0; i < MAX_ALIENS / 2; i++) {
        population++;
    }

    // simulate the alien invasion
    while (year < MAX_YEARS && population < MAX_ALIENS) {
        int tries = 0;

        // try to invade earth
        while (tries < MAX_TRIES && population < MAX_ALIENS) {
            population++;
            tries++;
        }

        // check if earth has been invaded
        if (checkInvasion(population)) {
            break;
        }

        // increase the year
        year += INCREMENT_YEAR;
    }

    // print the result
    printf("The probability of alien invasion in %d years is %.2f%%\n", year, calculateProbability(population, year));

    return 0;
}