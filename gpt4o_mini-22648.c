//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5
#define MAX_CARGO 50

typedef struct {
    char name[50];
    int distance; // in light-years
    int resources; // amount of resources available
} Planet;

typedef struct {
    char name[50];
    int fuel;
    int cargo_qty;
    char cargo[MAX_CARGO][50]; // Array for different cargo items
} Spaceship;

void initialize_planets(Planet planets[], int count) {
    const char *planet_names[] = {
        "Alderaan", "Hoth", "Dagobah", "Tatooine", "Endor", 
        "Naboo", "Kashyyyk", "Bespin", "Coruscant", "Mustafar"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].distance = rand() % 20 + 1; // Random distance 1-20 light-years
        planets[i].resources = rand() % 100 + 1; // Random resources 1-100
    }
}

void display_planets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("Planet: %s | Distance: %d light-years | Resources: %d\n", 
               planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void initialize_spaceships(Spaceship ships[], int count) {
    const char *ship_names[] = {
        "Star Cruiser", "Battle Star", "Galaxy Explorer", 
        "Space Explorer", "Wanderer"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(ships[i].name, ship_names[i]);
        ships[i].fuel = 100; // initial fuel
        ships[i].cargo_qty = 0; // initial cargo
    }
}

void display_spaceships(Spaceship ships[], int count) {
    printf("\nAvailable Spaceships:\n");
    for (int i = 0; i < count; i++) {
        printf("Spaceship: %s | Fuel: %d | Cargo: %d\n", 
               ships[i].name, ships[i].fuel, ships[i].cargo_qty);
    }
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        printf("Traveling to %s!\n", planet->name);
        printf("Remaining Fuel: %d\n", ship->fuel);
        if (planet->resources > 0) {
            printf("Collecting resources from %s\n", planet->name);
            int resources_collected = rand() % (planet->resources + 1);
            planet->resources -= resources_collected;
            strcpy(ship->cargo[ship->cargo_qty], "Resource");
            ship->cargo_qty++;
            printf("Collected %d resources!\n", resources_collected);
            printf("Current Cargo: %d\n", ship->cargo_qty);
        } else {
            printf("%s has no resources left!\n", planet->name);
        }
    } else {
        printf("Not enough fuel to travel to %s!\n", planet->name);
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];

    initialize_planets(planets, MAX_PLANETS);
    initialize_spaceships(ships, MAX_SHIPS);

    display_planets(planets, MAX_PLANETS);
    display_spaceships(ships, MAX_SHIPS);

    for (int i = 0; i < MAX_SHIPS; i++) {
        travel_to_planet(&ships[i], &planets[i]);
    }

    printf("\nJourney Completed. Thank you for exploring the cosmos!\n");
    return 0;
}