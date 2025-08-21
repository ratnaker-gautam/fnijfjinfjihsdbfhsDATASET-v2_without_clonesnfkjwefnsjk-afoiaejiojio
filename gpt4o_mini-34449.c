//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ACTIONS 3
#define MAX_SHIPS 3

typedef struct {
    char name[20];
    int resources;
    int dangerLevel;
} Planet;

typedef struct {
    char name[20];
    int fuel;
    int armor;
} Spaceship;

void initializePlanets(Planet planets[]) {
    const char *planetNames[] = {"Zyphon", "Axon", "Vortex", "Nebulon", "Quasara"};
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].resources = rand() % 100 + 1; // Random resources 1-100
        planets[i].dangerLevel = rand() % 10; // Random danger level 0-9
    }
}

void initializeSpaceships(Spaceship ships[]) {
    const char *shipNames[] = {"Star Cruiser", "Galaxy Explorer", "Nova Fighter"};

    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, shipNames[i]);
        ships[i].fuel = 100; // Start with full fuel
        ships[i].armor = 5;  // Start with basic armor
    }
}

void displayPlanetInfo(Planet planets[]) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %d: %s | Resources: %d | Danger Level: %d\n",
               i + 1, planets[i].name, planets[i].resources, planets[i].dangerLevel);
    }
}

void displaySpaceshipInfo(Spaceship ships[]) {
    printf("\nAvailable Spaceships:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("Spaceship %d: %s | Fuel: %d | Armor: %d\n",
               i + 1, ships[i].name, ships[i].fuel, ships[i].armor);
    }
}

void explorePlanet(Planet *planet, Spaceship *ship) {
    if (ship->fuel <= 0) {
        printf("You don't have enough fuel to explore!\n");
        return;
    }

    printf("\nExploring %s...\n", planet->name);
    ship->fuel -= 20; // Cost of exploration
    if (planet->dangerLevel < 5) {
        printf("You found %d resources!\n", planet->resources);
        ship->armor += planet->resources / 10; // Gain armor based on resources
    } else {
        printf("Danger! You encountered hostile lifeforms!\n");
        ship->armor -= planet->dangerLevel; // Lose armor based on danger level
    }

    // Ensure armor doesn't go below 0
    if (ship->armor < 0) {
        ship->armor = 0;
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];

    initializePlanets(planets);
    initializeSpaceships(ships);

    int choice, planetIndex, shipIndex;

    while (1) {
        displaySpaceshipInfo(ships);
        printf("Select a spaceship to use (1-%d): ", MAX_SHIPS);
        scanf("%d", &shipIndex);
        shipIndex -= 1;

        // Validate spaceship choice
        if (shipIndex < 0 || shipIndex >= MAX_SHIPS) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        displayPlanetInfo(planets);
        printf("Select a planet to explore (1-%d): ", MAX_PLANETS);
        scanf("%d", &planetIndex);
        planetIndex -= 1;

        // Validate planet choice
        if (planetIndex < 0 || planetIndex >= MAX_PLANETS) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        explorePlanet(&planets[planetIndex], &ships[shipIndex]);

        printf("Do you want to explore another planet? (1 for Yes, 0 for No): ");
        scanf("%d", &choice);
        if (choice == 0) {
            printf("Ending expedition...\n");
            break;
        }
    }

    printf("Thank you for exploring the galaxy!\n");
    return 0;
}