//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_NAME_LENGTH 30
#define SPACE_RANGE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance;
    int inhabitants;
    int resources;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int capacity;
    int cargo;
} Spaceship;

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Zyphon", "Aetheris", "Galactron", "Cryos", "Elysium"};
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].distance = rand() % SPACE_RANGE + 1; // Distance between 1 and SPACE_RANGE
        planets[i].inhabitants = rand() % 10000; // Random inhabitants
        planets[i].resources = rand() % 100; // Random resources
    }
}

void initializeSpaceships(Spaceship ships[], int count) {
    const char *shipNames[] = {"SS Explorer", "SS Discovery", "SS Voyager"};
    for (int i = 0; i < count; i++) {
        strcpy(ships[i].name, shipNames[i]);
        ships[i].fuel = 100; // full fuel
        ships[i].capacity = 50; // storage capacity
        ships[i].cargo = 0; // no cargo initially
    }
}

void printPlanets(Planet planets[], int count) {
    printf("\nList of Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("Planet: %s | Distance: %d Light Years | Inhabitants: %d | Resources: %d\n",
                planets[i].name,
                planets[i].distance,
                planets[i].inhabitants,
                planets[i].resources);
    }
}

void printSpaceships(Spaceship ships[], int count) {
    printf("\nList of Spaceships:\n");
    for (int i = 0; i < count; i++) {
        printf("Spaceship: %s | Fuel: %d | Capacity: %d | Cargo: %d\n",
                ships[i].name,
                ships[i].fuel,
                ships[i].capacity,
                ships[i].cargo);
    }
}

void travel(Spaceship *ship, Planet *planet) {
    if (ship->fuel <= 0) {
        printf("The spaceship has no fuel to travel!\n");
        return;
    }

    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to reach %s. You need %d fuel but only have %d.\n", 
            planet->name, planet->distance, ship->fuel);
        return;
    }

    printf("Traveling to %s...\n", planet->name);
    ship->fuel -= planet->distance; // Decrease fuel by distance traveled
    printf("Arrived at %s! Fuel remaining: %d\n", planet->name, ship->fuel);
}

void gatherResources(Spaceship *ship, Planet *planet) {
    if (ship->cargo + planet->resources > ship->capacity) {
        printf("Not enough capacity to gather resources from %s!\n", planet->name);
        return;
    }

    ship->cargo += planet->resources;
    planet->resources = 0; // Resources exhausted
    printf("Gathered resources from %s. Total cargo now: %d\n", planet->name, ship->cargo);
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    initializePlanets(planets, MAX_PLANETS);
    initializeSpaceships(ships, MAX_SHIPS);
    
    printPlanets(planets, MAX_PLANETS);
    printSpaceships(ships, MAX_SHIPS);

    int choice, planetIndex, shipIndex;
    
    while (1) {
        printf("\n1. Travel to a planet\n2. Gather resources from a planet\n3. Exit\nChoose an option: ");
        scanf("%d", &choice);
        if (choice == 3) {
            printf("Exiting the space adventure!\n");
            break;
        }

        printf("Select a spaceship (0-%d): ", MAX_SHIPS - 1);
        scanf("%d", &shipIndex);
        printf("Select a planet (0-%d): ", MAX_PLANETS - 1);
        scanf("%d", &planetIndex);

        if (choice == 1) {
            travel(&ships[shipIndex], &planets[planetIndex]);
        } else if (choice == 2) {
            gatherResources(&ships[shipIndex], &planets[planetIndex]);
        } else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}