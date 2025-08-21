//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_PLANETS 100
#define MAX_ALIEN_ATTACKS 10
#define MAX_ALIEN_SHIP_SIZE 10
#define MAX_PLANET_DEFENSES 10
#define MAX_DEFENSE_STRENGTH 100
#define MAX_ALIEN_TECHNOLOGY 10
#define MAX_PLANET_POPULATION 1000000

// Planet struct
typedef struct {
    char name[50];
    int defenseStrength;
    int population;
} Planet;

// Alien Attack struct
typedef struct {
    int numShips;
    int shipSize;
    int technology;
} AlienAttack;

// Function prototypes
void generatePlanets(Planet planets[], int numPlanets);
void generateAlienAttacks(AlienAttack attacks[], int numAttacks);
int calculateDefense(Planet planet, AlienAttack attack);
void simulateAlienInvasion(Planet planets[], AlienAttack attacks[], int numPlanets, int numAttacks);

int main() {
    srand(time(NULL));

    int numPlanets = MAX_PLANETS;
    int numAttacks = MAX_ALIEN_ATTACKS;

    Planet planets[numPlanets];
    AlienAttack attacks[numAttacks];

    generatePlanets(planets, numPlanets);
    generateAlienAttacks(attacks, numAttacks);

    simulateAlienInvasion(planets, attacks, numPlanets, numAttacks);

    return 0;
}

void generatePlanets(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        strcpy(planets[i].name, "Planet ");
        sprintf(&planets[i].name[7], "%d", i+1);
        planets[i].defenseStrength = rand() % MAX_DEFENSE_STRENGTH + 1;
        planets[i].population = rand() % MAX_PLANET_POPULATION + 1;
    }
}

void generateAlienAttacks(AlienAttack attacks[], int numAttacks) {
    for (int i = 0; i < numAttacks; i++) {
        attacks[i].numShips = rand() % MAX_ALIEN_SHIP_SIZE + 1;
        attacks[i].shipSize = rand() % MAX_ALIEN_SHIP_SIZE + 1;
        attacks[i].technology = rand() % MAX_ALIEN_TECHNOLOGY + 1;
    }
}

int calculateDefense(Planet planet, AlienAttack attack) {
    int defense = planet.defenseStrength;
    int numShips = attack.numShips;
    int shipSize = attack.shipSize;
    int technology = attack.technology;

    defense -= numShips * shipSize * technology;

    if (defense < 0) {
        defense = 0;
    }

    return defense;
}

void simulateAlienInvasion(Planet planets[], AlienAttack attacks[], int numPlanets, int numAttacks) {
    for (int i = 0; i < numAttacks; i++) {
        int planetIndex = rand() % numPlanets;
        int defense = calculateDefense(planets[planetIndex], attacks[i]);

        if (defense > 0) {
            printf("Planet %s repels the alien attack with %d defense points remaining.\n", planets[planetIndex].name, defense);
        } else {
            printf("Planet %s falls to the alien attack.\n", planets[planetIndex].name);
        }
    }
}