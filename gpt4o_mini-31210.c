//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5

typedef struct {
    char name[20];
    int distance;  // distance from home planet
    int resources; // resources available on the planet
} Planet;

typedef struct {
    char name[20];
    int fuel;           // amount of fuel in units
    int cargo_capacity; // maximum capacity of cargo
    int cargo;          // current cargo in units
} Ship;

void initialize_planets(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet%d", i + 1);
        planets[i].distance = rand() % 100 + 10; // distance between 10 and 109
        planets[i].resources = rand() % 100 + 20; // resources between 20 and 119
    }
}

void initialize_ships(Ship ships[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(ships[i].name, sizeof(ships[i].name), "Ship%d", i + 1);
        ships[i].fuel = rand() % 50 + 50; // fuel between 50 and 99
        ships[i].cargo_capacity = rand() % 50 + 20; // cargo capacity between 20 and 69
        ships[i].cargo = 0;
    }
}

void display_planets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf(" - %s: Distance: %d, Resources: %d\n", planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void display_ships(Ship ships[], int count) {
    printf("\nAvailable Ships:\n");
    for (int i = 0; i < count; i++) {
        printf(" - %s: Fuel: %d, Cargo: %d/%d\n", ships[i].name, ships[i].fuel, ships[i].cargo, ships[i].cargo_capacity);
    }
}

void travel_to_planet(Ship *ship, Planet *planet) {
    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to reach %s. Fuel needed: %d, Available: %d\n", planet->name, planet->distance, ship->fuel);
        return;
    }

    ship->fuel -= planet->distance;
    printf("%s has traveled to %s, Fuel left: %d\n", ship->name, planet->name, ship->fuel);
}

void collect_resources(Ship *ship, Planet *planet) {
    if (ship->cargo + planet->resources > ship->cargo_capacity) {
        printf("Not enough cargo capacity. Cannot collect resources from %s.\n", planet->name);
        return;
    }

    ship->cargo += planet->resources;
    planet->resources = 0; // resources collected
    printf("%s has collected resources from %s. Current cargo: %d\n", ship->name, planet->name, ship->cargo);
}

void play_game(Ship ships[], Planet planets[], int ship_count, int planet_count) {
    int choice = 0;
    
    while (1) {
        display_ships(ships, ship_count);
        display_planets(planets, planet_count);
        
        printf("\nSelect a Ship (1-%d) to travel: ", ship_count);
        int selected_ship;
        scanf("%d", &selected_ship);
        selected_ship--; // Convert to zero-indexed

        if (selected_ship < 0 || selected_ship >= ship_count) {
            printf("Invalid selection! Try again.\n");
            continue;
        }

        printf("Select a Planet (1-%d) to travel to: ", planet_count);
        int selected_planet;
        scanf("%d", &selected_planet);
        selected_planet--; // Convert to zero-indexed

        if (selected_planet < 0 || selected_planet >= planet_count) {
            printf("Invalid selection! Try again.\n");
            continue;
        }

        travel_to_planet(&ships[selected_ship], &planets[selected_planet]);
        collect_resources(&ships[selected_ship], &planets[selected_planet]);

        printf("\nContinue exploring? (1 for Yes, 0 for No): ");
        int cont;
        scanf("%d", &cont);
        if (!cont) break;
    }
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    Ship ships[MAX_SHIPS];

    initialize_planets(planets, MAX_PLANETS);
    initialize_ships(ships, MAX_SHIPS);

    printf("Welcome to the Space Adventure!\n");
    play_game(ships, planets, MAX_SHIPS, MAX_PLANETS);

    printf("Thank you for playing!\n");
    return 0;
}