//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <limits.h>

#define MAX_TRIALS 1000
#define MIN_POPULATION 1
#define MAX_POPULATION 1000000
#define MIN_TECHNOLOGY 1
#define MAX_TECHNOLOGY 100
#define MIN_DISTANCE 1
#define MAX_DISTANCE 100000
#define MIN_YEARS 1
#define MAX_YEARS 100000

double uniform(double min, double max) {
    return (rand() % 1000000) / 1000000.0 * (max - min) + min;
}

int main() {
    srand(time(NULL));

    int trials = MAX_TRIALS;
    int population = MIN_POPULATION;
    int technology = MIN_TECHNOLOGY;
    int distance = MIN_DISTANCE;
    int years = MIN_YEARS;

    printf("Alien Invasion Probability Calculator\n");
    printf("===============================\n");

    while (trials > 0) {
        printf("\nTrial %d:\n", trials);

        population = uniform(MIN_POPULATION, MAX_POPULATION);
        technology = uniform(MIN_TECHNOLOGY, MAX_TECHNOLOGY);
        distance = uniform(MIN_DISTANCE, MAX_DISTANCE);
        years = uniform(MIN_YEARS, MAX_YEARS);

        double probability = 1.0 - pow(0.5, technology);
        double chance = uniform(0.0, 1.0);

        if (chance <= probability) {
            printf("Invasion detected!\n");
        } else {
            printf("No invasion detected.\n");
        }

        trials--;
    }

    return 0;
}