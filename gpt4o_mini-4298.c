//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5

typedef struct {
    char name[20];
    int resources;
    int distance;
} Planet;

typedef struct {
    char name[20];
    int fuel;
} SpaceShip;

Planet planets[MAX_PLANETS];
SpaceShip ships[MAX_SHIPS];

void initializePlanets() {
    const char *planet_names[] = {"Zorin", "Xelon", "Grethar", "Jakos", "Fynex", 
                                  "Kramer", "Draxon", "Polaris", "Valtras", "Tyros"};
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].resources = rand() % 100 + 1; // Random resources between 1 and 100
        planets[i].distance = rand() % 500 + 100; // Random distance between 100 and 600
    }
}

void initializeShips() {
    const char *ship_names[] = {"Discovery", "Odyssey", "Voyager", "Endeavour", "Galileo"};
    
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, ship_names[i]);
        ships[i].fuel = rand() % 500 + 100; // Random fuel between 100 and 600
    }
}

void showPlanets() {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %s: Resources: %d, Distance: %dkm\n", planets[i].name, planets[i].resources, planets[i].distance);
    }
}

void showShips() {
    printf("Available Space Ships:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("Ship %s: Fuel: %d\n", ships[i].name, ships[i].fuel);
    }
}

void travelToPlanet(int ship_idx, int planet_idx) {
    if (ship_idx < 0 || ship_idx >= MAX_SHIPS || planet_idx < 0 || planet_idx >= MAX_PLANETS) {
        printf("Invalid ship or planet selection.\n");
        return;
    }
    
    SpaceShip *ship = &ships[ship_idx];
    Planet *planet = &planets[planet_idx];

    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to travel to %s. You need %dkm worth of fuel.\n", planet->name, planet->distance);
        return;
    }

    ship->fuel -= planet->distance; // Deduct fuel
    printf("%s traveling to %s...\n", ship->name, planet->name);
    printf("Arrived at %s. Gathering resources...\n", planet->name);
    
    if (planet->resources > 0) {
        printf("Collected %d resources from %s.\n", planet->resources, planet->name);
        planet->resources = 0; // Resources are depleted after collection
    } else {
        printf("No resources left on %s.\n", planet->name);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializePlanets();
    initializeShips();

    int choice;
    while (1) {
        printf("\n=== Space Adventure Menu ===\n");
        showShips();
        showPlanets();
        printf("Choose a ship (0-%d) to travel (or -1 to exit): ", MAX_SHIPS - 1);
        scanf("%d", &choice);
        
        if (choice == -1) {
            printf("Exiting the game. Safe travels!\n");
            break;
        }
        
        int planet_choice;
        printf("Choose a planet (0-%d) to travel to: ", MAX_PLANETS - 1);
        scanf("%d", &planet_choice);
        
        travelToPlanet(choice, planet_choice);
    }
    
    return 0;
}