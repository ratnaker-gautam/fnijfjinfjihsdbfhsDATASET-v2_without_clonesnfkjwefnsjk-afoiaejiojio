//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int resources;
    int distance;
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int fuel;
    int capacity;
} SpaceShip;

void initializePlanets(Planet planets[]) {
    const char *planetNames[MAX_PLANETS] = {"Earth", "Mars", "Kraken", "Zeta", "Gorgon"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].resources = rand() % 100 + 50; // Random resources between 50 and 150
        planets[i].distance = rand() % 500 + 100; // Random distance between 100 and 600
    }
}

void initializeSpaceShips(SpaceShip ships[]) {
    const char *shipNames[MAX_SHIPS] = {"Galactica", "Endeavour", "Apollo", "Voyager", "Discovery"};
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, shipNames[i]);
        ships[i].fuel = rand() % 500 + 100; // Random fuel between 100 and 600
        ships[i].capacity = rand() % 50 + 50; // Random capacity between 50 and 100
    }
}

void travelToPlanet(SpaceShip *ship, Planet *planet) {
    int fuelCost = planet->distance / 2; // Assume fuel cost is half the distance
    if (ship->fuel >= fuelCost) {
        ship->fuel -= fuelCost;
        printf("Traveling to %s...\n", planet->name);
        printf("Arrived at %s! Resources found: %d\n", planet->name, planet->resources);
        ship->capacity += planet->resources;
        planet->resources = 0; // Resources are consumed
    } else {
        printf("Not enough fuel to travel to %s. Current fuel: %d\n", planet->name, ship->fuel);
    }
}

void statusReport(SpaceShip *ship) {
    printf("Ship Name: %s\n", ship->name);
    printf("Fuel Level: %d\n", ship->fuel);
    printf("Resource Capacity: %d\n", ship->capacity);
}

void printPlanets(Planet planets[]) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s - Resources: %d, Distance: %d\n", i + 1, planets[i].name, planets[i].resources, planets[i].distance);
    }
}

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    SpaceShip ships[MAX_SHIPS];
    
    initializePlanets(planets);
    initializeSpaceShips(ships);

    int choice;
    int currentShipIndex = 0; // Start with the first ship

    while (1) {
        printf("\n--- Space Adventure ---\n");
        printf("1. Check Ship Status\n");
        printf("2. List Planets\n");
        printf("3. Travel to a planet\n");
        printf("4. Exit\n");
        
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                statusReport(&ships[currentShipIndex]);
                break;
            case 2:
                printPlanets(planets);
                break;
            case 3:
                printPlanets(planets);
                int planetChoice;
                printf("Select a planet (1-%d): ", MAX_PLANETS);
                scanf("%d", &planetChoice);
                if (planetChoice >= 1 && planetChoice <= MAX_PLANETS) {
                    travelToPlanet(&ships[currentShipIndex], &planets[planetChoice - 1]);
                } else {
                    printf("Invalid planet selection.\n");
                }
                break;
            case 4:
                printf("Exiting the Adventure. Safe travels, Captain!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}