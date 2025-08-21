//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100

// Alien structure
typedef struct {
    int type;
    int strength;
} Alien;

// Planet structure
typedef struct {
    int population;
    int technology;
    int defense;
} Planet;

void initAliens(Alien* aliens) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].type = rand() % 5;
        aliens[i].strength = rand() % 100;
    }
}

void attack(Alien* aliens, int numAliens, Planet* planet) {
    if (numAliens > planet->population) {
        printf("The aliens have invaded and taken over the planet!\n");
        exit(1);
    }

    printf("The aliens are attacking!\n");

    for (int i = 0; i < numAliens; i++) {
        int damage = aliens[i].strength - planet->defense;
        if (damage > 0) {
            planet->population -= damage;
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize aliens
    Alien aliens[MAX_ALIENS];
    initAliens(aliens);

    // Initialize planet
    Planet planet;
    planet.population = rand() % 1000;
    planet.technology = rand() % 100;
    planet.defense = rand() % 100;

    int year = 0;
    while (year < MAX_YEARS) {
        printf("Year %d:\n", year);

        // Check for alien invasion
        int numAliens = rand() % MAX_ALIENS;
        if (numAliens > 0) {
            attack(aliens, numAliens, &planet);
        }

        // Advance to next year
        year++;
    }

    return 0;
}