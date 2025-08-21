//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from the current position
    int resources; // Resources available to gather
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel; // Available fuel for the ship
    int cargo; // Current cargo
} Ship;

void initializePlanets(Planet planets[], int size) {
    const char *planetNames[] = {"Zyphor", "Aeloria", "Trion", "Grolea", "Fintar"};
    for (int i = 0; i < size; i++) {
        strncpy(planets[i].name, planetNames[i], MAX_NAME_LENGTH);
        planets[i].distance = rand() % 100 + 1; // Random distance between 1 and 100
        planets[i].resources = rand() % 50 + 10; // Random resources between 10 and 59
    }
}

void initializeShips(Ship ships[], int size) {
    const char *shipNames[] = {"Starship Enterprise", "Galactic Cruiser", "Space Raider"};
    for (int i = 0; i < size; i++) {
        strncpy(ships[i].name, shipNames[i], MAX_NAME_LENGTH);
        ships[i].fuel = rand() % 100 + 50; // Random fuel between 50 and 149
        ships[i].cargo = 0; // Initial cargo
    }
}

void printPlanets(Planet planets[], int size) {
    printf("Available Planets:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s | Distance: %d | Resources: %d\n", i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void printShips(Ship ships[], int size) {
    printf("Available Ships:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s | Fuel: %d | Cargo: %d\n", i + 1, ships[i].name, ships[i].fuel, ships[i].cargo);
    }
}

void explorePlanet(Ship *ship, Planet *planet) {
    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to reach %s\n", planet->name);
        return;
    }
    ship->fuel -= planet->distance;
    printf("Exploring %s...\n", planet->name);
    ship->cargo += planet->resources;
    planet->resources = 0; // Resources gathered
    printf("Collected resources: %d\n", ship->cargo);
}

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    Ship ships[MAX_SHIPS];

    initializePlanets(planets, MAX_PLANETS);
    initializeShips(ships, MAX_SHIPS);

    while (1) {
        printPlanets(planets, MAX_PLANETS);
        printShips(ships, MAX_SHIPS);

        int shipIndex, planetIndex;
        printf("Select your ship (1-%d) or 0 to exit: ", MAX_SHIPS);
        scanf("%d", &shipIndex);

        if (shipIndex == 0) {
            printf("Exiting the game. Safe travels!\n");
            break;
        }
        shipIndex--; // Adjust for index

        printf("Select a planet to explore (1-%d): ", MAX_PLANETS);
        scanf("%d", &planetIndex);
        planetIndex--; // Adjust for index

        if (shipIndex < 0 || shipIndex >= MAX_SHIPS || planetIndex < 0 || planetIndex >= MAX_PLANETS) {
            printf("Invalid selection.\n");
            continue;
        }

        if (planets[planetIndex].resources == 0) {
            printf("%s has no resources left to gather!\n", planets[planetIndex].name);
        } else {
            explorePlanet(&ships[shipIndex], &planets[planetIndex]);
        }
        
        printf("\n");
    }

    return 0;
}