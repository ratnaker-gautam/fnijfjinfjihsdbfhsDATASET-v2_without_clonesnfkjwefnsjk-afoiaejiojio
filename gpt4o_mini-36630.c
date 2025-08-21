//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from the starting point in light-years
    int resources; // Number of resources available on the planet
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel; // Fuel capacity
    int resources_collected; // Resources collected by the ship
} Spaceship;

void initializePlanets(Planet planets[]) {
    const char *planetNames[MAX_PLANETS] = {"Zephyr", "Aether", "Lumen", "Nebula", "Aurora"};
    srand(time(NULL));

    for(int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].distance = rand() % 500 + 50; // Random distance between 50 and 500 light-years
        planets[i].resources = rand() % 100 + 10; // Random resources between 10 and 100
    }
}

void initializeSpaceships(Spaceship ships[]) {
    const char *shipNames[MAX_SHIPS] = {"Falcon", "Eagle", "Raptor"};

    for(int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, shipNames[i]);
        ships[i].fuel = (rand() % 20 + 5) * 10; // Random fuel capacity between 50 and 200
        ships[i].resources_collected = 0;
    }
}

void displayPlanets(Planet planets[]) {
    printf("Available Planets:\n");
    for(int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %d: %s, Distance: %d light-years, Resources: %d\n",
               i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void displaySpaceships(Spaceship ships[]) {
    printf("Available Spaceships:\n");
    for(int i = 0; i < MAX_SHIPS; i++) {
        printf("Ship %d: %s, Fuel: %d, Resources Collected: %d\n",
               i + 1, ships[i].name, ships[i].fuel, ships[i].resources_collected);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        int resources_found = (rand() % planet->resources) + 1; // Collect some resources
        ship->resources_collected += resources_found;
        planet->resources -= resources_found; // Deplete the resources
        printf("%s traveled to %s and collected %d resources!\n", ship->name, planet->name, resources_found);
    } else {
        printf("%s does not have enough fuel to travel to %s!\n", ship->name, planet->name);
    }
}

void adventure(Spaceship ships[], Planet planets[]) {
    int ship_choice, planet_choice;
    
    while (1) {
        displaySpaceships(ships);
        printf("Choose a spaceship (1-%d) or 0 to exit: ", MAX_SHIPS);
        scanf("%d", &ship_choice);
        if (ship_choice == 0) break;
        
        if (ship_choice < 1 || ship_choice > MAX_SHIPS) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        Spaceship *selected_ship = &ships[ship_choice - 1];
        
        displayPlanets(planets);
        printf("Choose a planet to travel to (1-%d): ", MAX_PLANETS);
        scanf("%d", &planet_choice);
        
        if (planet_choice < 1 || planet_choice > MAX_PLANETS) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        Planet *selected_planet = &planets[planet_choice - 1];

        travelToPlanet(selected_ship, selected_planet);
        printf("%s's remaining fuel: %d\n", selected_ship->name, selected_ship->fuel);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];

    initializePlanets(planets);
    initializeSpaceships(ships);
    adventure(ships, planets);

    printf("Adventure ended. Thank you for playing!\n");
    return 0;
}