//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARGO 10
#define MAX_PLANETS 5
#define MAX_SHIPS 3

typedef struct {
    char name[20];
    int resources;
} Planet;

typedef struct {
    char name[20];
    int fuel;
    int cargo;
} SpaceShip;

typedef struct {
    char name[30];
    int distance;
    Planet planets[MAX_PLANETS];
} Galaxy;

void initializeGalaxy(Galaxy *galaxy) {
    strcpy(galaxy->name, "Nebula Sector");
    galaxy->distance = 1000;

    // Initializing planets with random resources
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(galaxy->planets[i].name, "Planet_%d", i + 1);
        galaxy->planets[i].resources = rand() % 100 + 1; // resources [1 - 100]
    }
}

void displayGalaxy(Galaxy *galaxy) {
    printf("Welcome to %s! Distance: %dkm\n", galaxy->name, galaxy->distance);
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf(" - %s: %d resources\n", galaxy->planets[i].name, galaxy->planets[i].resources);
    }
}

void encounter(SpaceShip *ship) {
    int event = rand() % 3;
    switch (event) {
        case 0:
            printf("%s has encountered a space pirate! Fuel reduced by 20.\n", ship->name);
            ship->fuel -= 20;
            if (ship->fuel < 0) ship->fuel = 0;
            break;
        case 1:
            printf("%s found a hidden cache! Fuel replenished by 30.\n", ship->name);
            ship->fuel += 30;
            break;
        case 2:
            printf("%s encountered a friendly merchant! Cargo increased by 2.\n", ship->name);
            ship->cargo += 2;
            if (ship->cargo > MAX_CARGO) ship->cargo = MAX_CARGO;
            break;
    }
}

void travel(Galaxy *galaxy, SpaceShip *ship) {
    if (ship->fuel <= 0) {
        printf("%s has no fuel to travel!\n", ship->name);
        return;
    }

    printf("%s is traveling to the galaxy...\n", ship->name);
    ship->fuel -= 10; // Fuel consumption
    if (ship->fuel < 0) ship->fuel = 0;

    encounter(ship);
}

void gatherResources(SpaceShip *ship, Planet *planet) {
    if (planet->resources <= 0) {
        printf("No resources left on %s!\n", planet->name);
        return;
    }

    int gather = rand() % (planet->resources + 1);
    ship->cargo += gather;
    planet->resources -= gather;

    printf("%s gathered %d resources from %s. Current cargo: %d.\n", ship->name, gather, planet->name, ship->cargo);
    if (ship->cargo > MAX_CARGO) ship->cargo = MAX_CARGO;
}

void reportStatus(SpaceShip *ship) {
    printf("Status of %s:\n", ship->name);
    printf(" - Fuel: %d\n", ship->fuel);
    printf(" - Cargo: %d\n", ship->cargo);
}

int main() {
    srand(time(0));

    Galaxy galaxy;
    initializeGalaxy(&galaxy);
    displayGalaxy(&galaxy);

    SpaceShip ships[MAX_SHIPS] = {
        {"Star Cruiser", 100, 0},
        {"Galaxy Explorer", 80, 0},
        {"Nebula Fighter", 60, 0}
    };

    for (int i = 0; i < MAX_SHIPS; i++) {
        travel(&galaxy, &ships[i]);
        int chosenPlanetIndex = rand() % MAX_PLANETS;
        gatherResources(&ships[i], &galaxy.planets[chosenPlanetIndex]);
        reportStatus(&ships[i]);
    }

    printf("Adventure in the %s concludes.\n", galaxy.name);
    return 0;
}