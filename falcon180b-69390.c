//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_TRIES 1000
#define MAX_DIMENSIONS 10
#define MAX_INVADERS 100
#define MAX_WEAPONS 10
#define MAX_POPULATION 1000000
#define MIN_POPULATION 1000
#define MIN_INVADERS 10
#define MIN_WEAPONS 1
#define MIN_DIMENSIONS 3

typedef struct {
    int population;
    int weapons;
    int invaders;
    int dimensions;
} Planet;

typedef struct {
    int population;
    int weapons;
    int invaders;
    int dimensions;
    int tries;
} Simulation;

void init_planet(Planet* planet) {
    planet->population = rand() % (MAX_POPULATION - MIN_POPULATION + 1) + MIN_POPULATION;
    planet->weapons = rand() % (MAX_WEAPONS - MIN_WEAPONS + 1) + MIN_WEAPONS;
    planet->invaders = rand() % (MAX_INVADERS - MIN_INVADERS + 1) + MIN_INVADERS;
    planet->dimensions = rand() % (MAX_DIMENSIONS - MIN_DIMENSIONS + 1) + MIN_DIMENSIONS;
}

void init_simulation(Simulation* simulation) {
    simulation->population = rand() % (MAX_POPULATION - MIN_POPULATION + 1) + MIN_POPULATION;
    simulation->weapons = rand() % (MAX_WEAPONS - MIN_WEAPONS + 1) + MIN_WEAPONS;
    simulation->invaders = rand() % (MAX_INVADERS - MIN_INVADERS + 1) + MIN_INVADERS;
    simulation->dimensions = rand() % (MAX_DIMENSIONS - MIN_DIMENSIONS + 1) + MIN_DIMENSIONS;
    simulation->tries = 0;
}

bool simulate_invasion(Simulation* simulation) {
    int i;
    bool success = false;
    for (i = 0; i < simulation->tries; i++) {
        int invaders_killed = rand() % simulation->weapons + 1;
        int invaders_remaining = simulation->invaders - invaders_killed;
        if (invaders_remaining <= 0) {
            success = true;
            break;
        } else if (invaders_remaining < simulation->population) {
            simulation->population -= invaders_remaining;
            simulation->invaders = 0;
            success = true;
            break;
        }
        simulation->invaders = invaders_remaining;
    }
    if (!success && simulation->tries < MAX_TRIES) {
        simulation->tries++;
    }
    return success;
}

int main() {
    srand(time(NULL));
    Planet earth;
    init_planet(&earth);
    Simulation simulation;
    init_simulation(&simulation);

    int i;
    for (i = 0; i < MAX_TRIES; i++) {
        if (simulate_invasion(&simulation)) {
            printf("Earth survived the invasion!\n");
            break;
        }
    }

    if (i == MAX_TRIES) {
        printf("Earth was destroyed by the alien invasion.\n");
    }

    return 0;
}