//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 10
#define SYSTEM_SIZE 10

typedef struct {
    char name[30];
    float distance; // Distance from the home planet
    int resources; // Resources available on the planet
} Planet;

typedef struct {
    char name[30];
    float fuel; // Current fuel level
    float position; // Current position in space
} Spaceship;

void initialize_planets(Planet planets[], int *planet_count) {
    const char *planet_names[] = {"Aegis", "Zenthon", "Galadris", "Ceres", "Kronis"};

    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].distance = ((float)(rand() % SYSTEM_SIZE) + 1) * 10; 
        planets[i].resources = rand() % 100 + 1; // Resources between 1 and 100
    }
    *planet_count = MAX_PLANETS;
}

void initialize_spaceships(Spaceship ships[], int *ship_count) {
    const char *ship_names[] = {"Falcon", "Starcruiser", "Nebula", "Aether", "Titan"};

    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, ship_names[i]);
        ships[i].fuel = (float)(rand() % 100 + 1); // Random fuel between 1 and 100
        ships[i].position = 0; // Start at home planet
    }
    *ship_count = MAX_SHIPS;
}

void travel(Spaceship *ship, Planet planet) {
    printf("Traveling to %s...\n", planet.name);
    sleep(1); // Simulates travel time
    if (ship->fuel < planet.distance / 10) {
        printf("Not enough fuel to reach %s. Please refuel!\n", planet.name);
        return;
    }
    
    ship->position = planet.distance; // Update the position to the planet's distance
    ship->fuel -= planet.distance / 10; // Reduce fuel based on distance
    printf("Arrived at %s. Available resources: %d\n", planet.name, planet.resources);
}

void refuel(Spaceship *ship) {
    printf("Refueling %s...\n", ship->name);
    ship->fuel = 100.0; // Refuel to full capacity
    printf("%s refueled! Current fuel: %.2f\n", ship->name, ship->fuel);
}

void explore(Spaceship *ship, Planet planets[], int planet_count) {
    int random_planet = rand() % planet_count; // Pick a random planet
    travel(ship, planets[random_planet]);
}

void list_spaceships(Spaceship ships[], int ship_count) {
    printf("Available Spaceships:\n");
    for (int i = 0; i < ship_count; i++) {
        printf("%d: %s | Fuel: %.2f | Position: %.2f\n", i + 1, ships[i].name, ships[i].fuel, ships[i].position);
    }
}

void list_planets(Planet planets[], int planet_count) {
    printf("Known Planets:\n");
    for (int i = 0; i < planet_count; i++) {
        printf("%d: %s | Distance: %.2f | Resources: %d\n", i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    int planet_count, ship_count;

    initialize_planets(planets, &planet_count);
    initialize_spaceships(ships, &ship_count);

    int choice;
    while (1) {
        printf("\n--- Galactic Explorer ---\n");
        list_spaceships(ships, ship_count);
        list_planets(planets, planet_count);
        printf("Select an action:\n");
        printf("1. Explore a random planet\n");
        printf("2. Refuel a spaceship\n");
        printf("3. Quit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Choose a spaceship (Enter a number): ");
                int ship_selection;
                scanf("%d", &ship_selection);
                if (ship_selection < 1 || ship_selection > ship_count) {
                    printf("Invalid spaceship selection!\n");
                } else {
                    explore(&ships[ship_selection - 1], planets, planet_count);
                }
                break;
            case 2:
                printf("Choose a spaceship to refuel (Enter a number): ");
                int refuel_selection;
                scanf("%d", &refuel_selection);
                if (refuel_selection < 1 || refuel_selection > ship_count) {
                    printf("Invalid selection!\n");
                } else {
                    refuel(&ships[refuel_selection - 1]);
                }
                break;
            case 3:
                printf("Ending the Galactic Adventure. Safe travels!\n");
                return 0;
            default:
                printf("Invalid option! Try again.\n");
        }
    }
    return 0;
}