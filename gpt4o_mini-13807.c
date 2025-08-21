//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 10

typedef struct {
    char name[20];
    int distance;
    int resources;
} Planet;

typedef struct {
    char name[20];
    int fuel;
    int cargo;
    int has_hyperdrive;
} Spaceship;

void initialize_planets(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet_%d", i + 1);
        planets[i].distance = rand() % 500 + 100; // Distance between 100 to 600 light years
        planets[i].resources = rand() % 1000; // Resources ranging from 0 to 999
    }
}

void initialize_spaceships(Spaceship ships[]) {
    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship_%d", i + 1);
        ships[i].fuel = rand() % 100 + 50; // Fuel between 50 to 150 units
        ships[i].cargo = 0; // Start with 0 cargo
        ships[i].has_hyperdrive = rand() % 2; // Each ship has a 50% chance of having a hyperdrive
    }
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel < planet->distance) {
        printf("%s does not have enough fuel to travel to %s. \n", ship->name, planet->name);
    } else {
        ship->fuel -= planet->distance;
        printf("%s has traveled to %s and found %d resources.\n", ship->name, planet->name, planet->resources);
        ship->cargo += planet->resources; // Collect resources
        planet->resources = 0; // Resources are now harvested
    }
}

void show_status(Spaceship *ship) {
    printf("Current Status of %s:\n", ship->name);
    printf("Fuel: %d\n", ship->fuel);
    printf("Cargo: %d\n", ship->cargo);
    printf("Hyperdrive: %s\n", ship->has_hyperdrive ? "Available" : "Not Available");
    printf("--------------------------------\n");
}

void display_planets(Planet planets[]) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Name: %s, Distance: %d light years, Resources: %d\n", 
               planets[i].name, planets[i].distance, planets[i].resources);
    }
    printf("--------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];

    initialize_planets(planets);
    initialize_spaceships(ships);

    int ship_index, planet_index;

    while (1) {
        printf("Select a spaceship (1 to %d) to travel: ", MAX_SHIPS);
        scanf("%d", &ship_index);
        ship_index--; // Adjust for 0-based index

        if (ship_index < 0 || ship_index >= MAX_SHIPS) {
            printf("Invalid selection. Try again.\n");
            continue;
        }

        show_status(&ships[ship_index]);
        display_planets(planets);
        
        printf("Select a planet to travel to (1 to %d): ", MAX_PLANETS);
        scanf("%d", &planet_index);
        planet_index--; // Adjust for 0-based index

        if (planet_index < 0 || planet_index >= MAX_PLANETS) {
            printf("Invalid selection. Try again.\n");
            continue;
        }

        travel_to_planet(&ships[ship_index], &planets[planet_index]);

        // Check if user wants to exit
        char choice;
        printf("Do you want to continue exploring (y/n)? ");
        scanf(" %c", &choice);
        if (choice == 'n') {
            printf("Ending the adventure. Safe travels!\n");
            break;
        }
    }

    return 0;
}