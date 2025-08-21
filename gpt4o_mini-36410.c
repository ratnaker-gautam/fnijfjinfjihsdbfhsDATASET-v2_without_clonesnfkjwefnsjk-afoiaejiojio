//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from starting point
    int resources; // Resources available on the planet
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel; // Fuel available for the spaceship
    int power; // Power level of the spaceship
} Spaceship;

typedef struct {
    Spaceship ships[MAX_SHIPS];
    int shipCount;
} Fleet;

void initializePlanets(Planet planets[], int count) {
    const char *names[] = {"Zenith", "Pluto", "Nebulae", "Andromeda", "Orion", 
                           "Vortex", "Cosmos", "Sirius", "Titan", "Galactica"};
    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].distance = rand() % 1000 + 100; // Random distance between 100 and 1100
        planets[i].resources = rand() % 50 + 50; // Random resources between 50 and 100
    }
}

void createSpaceship(Spaceship *ship, const char *name) {
    strcpy(ship->name, name);
    ship->fuel = rand() % 100 + 50; // Random fuel between 50 and 150
    ship->power = rand() % 50 + 50; // Random power between 50 and 100
}

void createFleet(Fleet *fleet) {
    fleet->shipCount = 0;
    createSpaceship(&fleet->ships[0], "Star Cruiser");
    createSpaceship(&fleet->ships[1], "Galactic Explorer");
    fleet->shipCount = 2; // Initial count
}

void displayPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("Planet %s - Distance: %d km, Resources: %d units\n",
               planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void displayFleet(Fleet *fleet) {
    printf("\nFleet Status:\n");
    for (int i = 0; i < fleet->shipCount; i++) {
        printf("Ship Name: %s - Fuel: %d - Power: %d\n",
               fleet->ships[i].name, fleet->ships[i].fuel, fleet->ships[i].power);
    }
}

void travelToPlanet(Fleet *fleet, Planet *planet) {
    for (int i = 0; i < fleet->shipCount; i++) {
        Spaceship *ship = &fleet->ships[i];
        
        if (ship->fuel >= planet->distance) {
            printf("\nTravelling to %s...\n", planet->name);
            ship->fuel -= planet->distance; // Decrease fuel accordingly
            printf("Arrived at %s.\n", planet->name);
            printf("%d resources collected from this planet.\n", planet->resources);
            ship->power += (planet->resources / 2); // Gain power from resources
            printf("Ship %s Power increased to %d.\n", ship->name, ship->power);
        } else {
            printf("\nNot enough fuel in %s to travel to %s!\n", ship->name, planet->name);
        }
    }
}

void repairShip(Fleet *fleet, int shipIndex) {
    if (shipIndex < 0 || shipIndex >= fleet->shipCount) {
        printf("Invalid ship index!\n");
        return;
    }
    Spaceship *ship = &fleet->ships[shipIndex];
    
    if (ship->fuel < 50) {
        printf("Repairing %s...\n", ship->name);
        ship->fuel += 20; // Repairing gives fuel
        ship->power += 10; // Repairing also boosts power
        printf("%s repaired. Fuel: %d, Power: %d\n", ship->name, ship->fuel, ship->power);
    } else {
        printf("%s does not need repairs.\n", ship->name);
    }
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    Fleet fleet;
    
    initializePlanets(planets, MAX_PLANETS);
    createFleet(&fleet);

    displayPlanets(planets, MAX_PLANETS);
    displayFleet(&fleet);

    for (int i = 0; i < MAX_PLANETS; i++) {
        travelToPlanet(&fleet, &planets[i]);
        sleep(1); // Simulate time taken to travel
        if (i % 3 == 0) { // Repair every third stop
            repairShip(&fleet, 0); // Repair the first ship
        }
    }

    printf("\nMission Complete! All ships returning home.\n");
    return 0;
}