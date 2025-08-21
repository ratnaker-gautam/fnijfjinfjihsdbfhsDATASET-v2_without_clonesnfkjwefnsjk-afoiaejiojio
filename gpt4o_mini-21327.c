//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 30
#define MAX_SHIPS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from the starting point
    int resources; // Resources found on the planet
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel; // Fuel remaining
    int cargo; // Current resources being transported
} Spaceship;

void initializePlanets(Planet planets[], int count) {
    const char* planetNames[] = {
        "Zosma", "Antares", "Beta Centauri",
        "Sirius", "Proxima Centauri", "Aldebaran", 
        "Rigel", "Polaris", "Vega", "Spica"
    };
    srand(time(NULL));
    
    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, planetNames[i], MAX_NAME_LENGTH);
        planets[i].distance = rand() % 100 + 1; // 1 to 100 distance units
        planets[i].resources = rand() % 100 + 1; // 1 to 100 resources units
    }
}

void initializeSpaceships(Spaceship ships[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(ships[i].name, MAX_NAME_LENGTH, "Ship-%d", i + 1);
        ships[i].fuel = 100; // Start with full fuel
        ships[i].cargo = 0;  // No resources in cargo initially
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: Distance: %d, Resources: %d\n", planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        printf("Traveling to planet %s...\n", planet->name);
        printf("Arrived at %s. Found resources: %d\n", planet->name, planet->resources);
        ship->cargo += planet->resources; // Collect resources
        printf("Cargo now holds: %d resources.\n", ship->cargo);
    } else {
        printf("Not enough fuel to reach %s. Current fuel: %d, Required: %d.\n",
            planet->name, ship->fuel, planet->distance);
    }
}

void displaySpaceshipStatus(Spaceship* ship) {
    printf("%s Status:\n", ship->name);
    printf("Fuel: %d\n", ship->fuel);
    printf("Cargo: %d\n", ship->cargo);
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    initializePlanets(planets, MAX_PLANETS);
    initializeSpaceships(ships, MAX_SHIPS);

    int shipChoice = 0, planetChoice = 0;
    char continueExploring;

    do {
        displayPlanets(planets, MAX_PLANETS);
        printf("Choose a spaceship (1 to %d): ", MAX_SHIPS);
        scanf("%d", &shipChoice);
        shipChoice--; // Adjust for array index

        if (shipChoice < 0 || shipChoice >= MAX_SHIPS) {
            printf("Invalid ship choice. Please try again.\n");
            continue;
        }

        displaySpaceshipStatus(&ships[shipChoice]);

        printf("Choose a planet to explore (1 to %d): ", MAX_PLANETS);
        scanf("%d", &planetChoice);
        planetChoice--; // Adjust for array index

        if (planetChoice < 0 || planetChoice >= MAX_PLANETS) {
            printf("Invalid planet choice. Please try again.\n");
            continue;
        }

        travelToPlanet(&ships[shipChoice], &planets[planetChoice]);

        printf("Continue exploring? (y/n): ");
        scanf(" %c", &continueExploring);

    } while (continueExploring == 'y' || continueExploring == 'Y');

    printf("Thanks for exploring the universe!\n");
    return 0;
}