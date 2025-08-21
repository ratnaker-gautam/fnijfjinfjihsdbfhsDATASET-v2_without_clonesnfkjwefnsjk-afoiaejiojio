//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int topSpeed; // in parsecs
    int shields;   // shield strength
} Starship;

typedef struct {
    char name[NAME_LENGTH];
    int resources; // available resources
    int dangerLevel; // danger level (1-10)
} Planet;

void initializeStarship(Starship *ship, const char *name, int speed, int shields) {
    strncpy(ship->name, name, NAME_LENGTH);
    ship->topSpeed = speed;
    ship->shields = shields;
}

void initializePlanet(Planet *planet, const char *name, int resources, int dangerLevel) {
    strncpy(planet->name, name, NAME_LENGTH);
    planet->resources = resources;
    planet->dangerLevel = dangerLevel;
}

void explorePlanet(Starship *ship, Planet *planet) {
    if (planet->dangerLevel > ship->shields / 10) {
        printf("Danger! %s is too dangerous to explore!\n", planet->name);
        return;
    }

    printf("Exploring %s...\n", planet->name);
    int foundResources = rand() % planet->resources;
    printf("You found %d resources on %s!\n", foundResources, planet->name);
}

void displayShipInfo(Starship *ship) {
    printf("Starship Name: %s\n", ship->name);
    printf("Top Speed: %d parsecs\n", ship->topSpeed);
    printf("Shields: %d\n", ship->shields);
}

void displayPlanetInfo(Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Resources: %d\n", planet->resources);
    printf("Danger Level: %d\n", planet->dangerLevel);
}

void showGalaxy(Planet planets[], int count) {
    printf("== Planetary Systems ==\n");
    for (int i = 0; i < count; i++) {
        displayPlanetInfo(&planets[i]);
    }
}

int main() {
    srand(time(0));  // Seed for random number generation

    Starship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];

    // Initialize starships
    initializeStarship(&ships[0], "USS Voyager", 7, 100);
    initializeStarship(&ships[1], "Galactic Cruiser", 12, 80);
    initializeStarship(&ships[2], "Star Drifter", 6, 120);
    initializeStarship(&ships[3], "Nebula Explorer", 10, 90);
    initializeStarship(&ships[4], "Cosmic Cultivator", 5, 70);
    
    // Initialize planets
    initializePlanet(&planets[0], "Planet X", 300, 5);
    initializePlanet(&planets[1], "Zylox", 150, 8);
    initializePlanet(&planets[2], "Mars 2", 200, 2);
    initializePlanet(&planets[3], "Titan", 400, 7);
    initializePlanet(&planets[4], "Juno", 250, 3);
    initializePlanet(&planets[5], "Ceres", 150, 6);
    initializePlanet(&planets[6], "Xeon", 350, 5);
    initializePlanet(&planets[7], "Hyperion", 500, 9);
    initializePlanet(&planets[8], "Nebula 7", 100, 4);
    initializePlanet(&planets[9], "Omega Prime", 700, 1);

    // Game loop
    int choice;
    do {
        printf("\n=== Cosmic Exploration ===\n");
        printf("1. View Starship Info\n");
        printf("2. Explore a Planet\n");
        printf("3. Show Galaxy\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_SHIPS; i++) {
                    displayShipInfo(&ships[i]);
                }
                break;
            case 2:
                printf("Select a planet to explore (0 to %d): ", MAX_PLANETS - 1);
                int planetChoice;
                scanf("%d", &planetChoice);
                if (planetChoice < 0 || planetChoice >= MAX_PLANETS) {
                    printf("Invalid planet selection!\n");
                } else {
                    explorePlanet(&ships[0], &planets[planetChoice]); // Assuming USS Voyager is the user's ship
                }
                break;
            case 3:
                showGalaxy(planets, MAX_PLANETS);
                break;
            case 0:
                printf("Ending cosmic exploration. Safe travels!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}