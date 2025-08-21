//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ATTEMPTS 100
#define MIN_DISTANCE 0.1
#define MAX_DISTANCE 10.0
#define MIN_POPULATION 1000
#define MAX_POPULATION 1000000
#define MIN_TECHNOLOGY 1
#define MAX_TECHNOLOGY 10
#define PROBABILITY_THRESHOLD 0.5

struct Planet {
    double distance;
    int population;
    int technology;
};

double rand_double(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

int main() {
    srand(time(NULL));

    int attempts = 0;
    double probability = 0.0;

    while (probability < PROBABILITY_THRESHOLD && attempts < MAX_ATTEMPTS) {
        struct Planet earth = {rand_double(MIN_DISTANCE, MAX_DISTANCE),
                              rand() % (MAX_POPULATION - MIN_POPULATION + 1) + MIN_POPULATION,
                              rand() % (MAX_TECHNOLOGY - MIN_TECHNOLOGY + 1) + MIN_TECHNOLOGY};
        struct Planet alien = {rand_double(MIN_DISTANCE, MAX_DISTANCE),
                              rand() % (MAX_POPULATION - MIN_POPULATION + 1) + MIN_POPULATION,
                              rand() % (MAX_TECHNOLOGY - MIN_TECHNOLOGY + 1) + MIN_TECHNOLOGY};

        double distance_factor = 1.0 - (earth.distance / MAX_DISTANCE);
        double population_factor = 1.0 - ((double)earth.population / MAX_POPULATION);
        double technology_factor = 1.0 - ((double)earth.technology / MAX_TECHNOLOGY);

        probability = distance_factor * population_factor * technology_factor;

        attempts++;
    }

    if (probability >= PROBABILITY_THRESHOLD) {
        printf("Alien invasion is probable.\n");
    } else {
        printf("Alien invasion is not probable.\n");
    }

    return 0;
}