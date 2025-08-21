//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_HUMANS 10000
#define INITIAL_POPULATION 100
#define ALIEN_INVASION_CHANCE 0.1
#define HUMAN_SURVIVAL_CHANCE 0.5
#define DESTRUCTION_RATE 0.1
#define RESISTANCE_FACTOR 0.1
#define MAX_YEARS 10
#define MIN_YEARS 1
#define INITIAL_YEAR 0

typedef struct {
    int alienPopulation;
    int humanPopulation;
    int year;
} World;

void setupWorld(World* world) {
    world->alienPopulation = 0;
    world->humanPopulation = INITIAL_POPULATION;
    world->year = INITIAL_YEAR;
}

void simulateYear(World* world, int alienInvasionChance, int humanSurvivalChance, int destructionRate, int resistanceFactor) {
    int aliens = world->alienPopulation;
    int humans = world->humanPopulation;

    srand(time(NULL));

    for (int i = 0; i < aliens; i++) {
        if (rand() % 100 < alienInvasionChance) {
            humans--;
        }
    }

    for (int i = 0; i < humans; i++) {
        if (rand() % 100 < humanSurvivalChance) {
            humans++;
        }
    }

    if (rand() % 100 < destructionRate) {
        humans -= humans * resistanceFactor;
    }

    world->humanPopulation = humans;
}

int main() {
    World world;
    setupWorld(&world);

    int alienInvasionChance = ALIEN_INVASION_CHANCE;
    int humanSurvivalChance = HUMAN_SURVIVAL_CHANCE;
    int destructionRate = DESTRUCTION_RATE;
    int resistanceFactor = RESISTANCE_FACTOR;

    for (int i = INITIAL_YEAR; i <= MAX_YEARS; i++) {
        if (i == MIN_YEARS) {
            alienInvasionChance *= 2;
            humanSurvivalChance /= 2;
            destructionRate *= 2;
            resistanceFactor /= 2;
        }

        printf("Year %d:\n", i);
        printf("Alien population: %d\n", world.alienPopulation);
        printf("Human population: %d\n", world.humanPopulation);

        simulateYear(&world, alienInvasionChance, humanSurvivalChance, destructionRate, resistanceFactor);
    }

    return 0;
}