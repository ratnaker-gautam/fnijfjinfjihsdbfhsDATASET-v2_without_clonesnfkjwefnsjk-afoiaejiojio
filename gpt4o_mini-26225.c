//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define PLANET_NAME_LENGTH 30
#define MAX_SPACESHIPS 5

typedef struct {
    char name[PLANET_NAME_LENGTH];
    int distance; // distance from Earth in light years
    int resources; // amount of resources available
} Planet;

typedef struct {
    char name[PLANET_NAME_LENGTH];
    int position; // index of planet
    int fuel; // current fuel
    int cargo; // resources being transported
} Spaceship;

void initializePlanets(Planet planets[], int count) {
    const char* names[] = {"Zeta Prime", "Alpha Centauri", "Beta Vortex", "Gamma Nebula", "Delta Quadrant",
                           "Omega Sector", "Kappa Star", "Epsilon Belt", "Phi Cluster", "Sigma Void"};
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].distance = rand() % 50 + 1; // distance between 1 to 50 light years
        planets[i].resources = rand() % 100 + 1; // resources between 1 to 100
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s | Distance: %d light years | Resources: %d\n",
               i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void initializeSpaceships(Spaceship spaceships[], int count) {
    const char* shipNames[] = {"SS Voyager", "SS Enterprise", "SS Discovery", "SS Ascendant", "SS Odyssey"};
    
    for (int i = 0; i < count; i++) {
        strcpy(spaceships[i].name, shipNames[i]);
        spaceships[i].position = -1; // not currently docked at any planet
        spaceships[i].fuel = 100; // start with 100 units of fuel
        spaceships[i].cargo = 0; // no resources initially
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        ship->position = (int)(planet - planet); // update position to the planet index
        printf("%s has traveled to %s!\n", ship->name, planet->name);
    } else {
        printf("Not enough fuel to reach %s!\n", planet->name);
    }
}

void mineResources(Spaceship *ship, Planet *planet) {
    if (ship->position == (int)(planet - planet) && planet->resources > 0) {
        int mined = rand() % (planet->resources + 1); // mine random amount of resources
        ship->cargo += mined;
        planet->resources -= mined;
        printf("%s mined %d resources from %s!\n", ship->name, mined, planet->name);
    } else {
        printf("%s is not docked at %s!\n", ship->name, planet->name);
    }
}

void displaySpaceships(Spaceship spaceships[], int count) {
    printf("\nSpaceships Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s | Position: %d | Fuel: %d | Cargo: %d\n",
               spaceships[i].name, spaceships[i].position, spaceships[i].fuel, spaceships[i].cargo);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship spaceships[MAX_SPACESHIPS];

    initializePlanets(planets, MAX_PLANETS);
    initializeSpaceships(spaceships, MAX_SPACESHIPS);

    displayPlanets(planets, MAX_PLANETS);
    displaySpaceships(spaceships, MAX_SPACESHIPS);

    // Simulate a space adventure
    travelToPlanet(&spaceships[0], &planets[2]); // SS Voyager travels to Beta Vortex
    mineResources(&spaceships[0], &planets[2]); // mines resources from Beta Vortex
    travelToPlanet(&spaceships[0], &planets[5]); // travels to Delta Quadrant
    mineResources(&spaceships[0], &planets[5]); // tries to mine resources from Delta Quadrant

    displaySpaceships(spaceships, MAX_SPACESHIPS);
    
    // Final status
    printf("\nAdventure completed. Final spaceships and planet status:\n");
    displayPlanets(planets, MAX_PLANETS);
    displaySpaceships(spaceships, MAX_SPACESHIPS);

    return 0;
}