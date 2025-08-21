//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LIFEFORMS 100
#define MAX_PLANETS 50

typedef struct {
    char name[30];
    int intelligence;
    int technology;
    int hostility;
} AlienLifeform;

typedef struct {
    char name[30];
    int distance; // In light years
    int population;
    int resources;
} Planet;

void initializeAlienLifeforms(AlienLifeform aliens[], int count) {
    const char *names[] = {"Zorgon", "Blipblorp", "Fleeb", "Nerfok", "Gronk", "Zylox", "Turbog", "Pluxo", "Xarg", "Quip"};
    
    for (int i = 0; i < count; i++) {
        snprintf(aliens[i].name, sizeof(aliens[i].name), "%s", names[rand() % 10]);
        aliens[i].intelligence = rand() % 101;  // 0 to 100
        aliens[i].technology = rand() % 101;    // 0 to 100
        aliens[i].hostility = rand() % 101;      // 0 to 100
    }
}

void initializePlanets(Planet planets[], int count) {
    const char *names[] = {"Terra", "Venus", "Mars", "Jupiter", "Saturn", "Neptune", "Pluto", "Proxima Centauri b", "Alpha Centauri A", "Kepler-452b"};
    
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[rand() % 10]);
        planets[i].distance = rand() % 1001; // Up to 1000 light years
        planets[i].population = rand() % 1000000001; // Up to 1 billion
        planets[i].resources = rand() % 1001; // Up to 1000 resource units
    }
}

int calculateInvasionProbability(AlienLifeform alien, Planet planet) {
    int baseProbability = (alien.intelligence + alien.technology - alien.hostility) / 3;
    if (planet.population > 500000000) {
        baseProbability -= (planet.population / 100000000);
    }
    if (planet.resources < 500) {
        baseProbability += (500 - planet.resources) / 10;
    }
    if (planet.distance > 500) {
        baseProbability -= (planet.distance / 100);
    }

    return (baseProbability < 0) ? 0 : (baseProbability > 100) ? 100 : baseProbability;
}

void displayInvasionProbabilities(AlienLifeform aliens[], int alienCount, Planet planets[], int planetCount) {
    for (int i = 0; i < alienCount; i++) {
        for (int j = 0; j < planetCount; j++) {
            int probability = calculateInvasionProbability(aliens[i], planets[j]);
            printf("Invasion probability of %s on %s: %d%%\n", aliens[i].name, planets[j].name, probability);
        }
    }
}

int main() {
    srand(time(0));
    
    AlienLifeform aliens[MAX_LIFEFORMS];
    Planet planets[MAX_PLANETS];

    initializeAlienLifeforms(aliens, MAX_LIFEFORMS);
    initializePlanets(planets, MAX_PLANETS);

    printf("Alien Invasion Probability Calculator\n");
    printf("--------------------------------------\n");
    displayInvasionProbabilities(aliens, MAX_LIFEFORMS, planets, MAX_PLANETS);

    return 0;
}