//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int danger_level;
    int distance; // Distance from current location
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int health;
    int current_planet;
} Spaceship;

void initialize_planets(Planet planets[], int count) {
    const char *planet_names[] = {
        "Zyphor", "Trion", "Gorgon", "Celephor", "Quintar",
        "Nebulon", "Astoria", "Draxon", "Vormax", "Sytheris"
    };

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].resources = rand() % 100 + 1;  // Resources between 1 and 100
        planets[i].danger_level = rand() % 10;    // Danger level between 0 and 9
        planets[i].distance = rand() % 1000 + 1;  // Distance between 1 and 1000
    }
}

void display_planet_info(Planet planet) {
    printf("Exploring Planet: %s\n", planet.name);
    printf("Resources: %d\n", planet.resources);
    printf("Danger Level: %d\n", planet.danger_level);
    printf("Distance from current location: %d light-years\n", planet.distance);
}

void travel_to_planet(Spaceship *ship, Planet planet) {
    if (ship->fuel < planet.distance) {
        printf("Not enough fuel to travel to %s!\n", planet.name);
        return;
    }
    ship->fuel -= planet.distance;
    ship->current_planet = planet.danger_level;
    printf("Traveling to %s...\n", planet.name);
    printf("Arrived at %s. Remaining fuel: %d\n", planet.name, ship->fuel);
    display_planet_info(planet);
}

void scavenge_resources(Spaceship *ship, Planet planet) {
    if (planet.resources <= 0) {
        printf("No resources left to scavenge on %s!\n", planet.name);
        return;
    }
    printf("Scavenging resources from %s...\n", planet.name);
    ship->fuel += planet.resources / 2; // Gain half the resources as fuel
    planet.resources = 0; // Resources depleted
    printf("Gained fuel! Current fuel: %d\n", ship->fuel);
}

void repair_spaceship(Spaceship *ship) {
    ship->health = 100;
    printf("Spaceship repaired to full health!\n");
}

int main() {
    srand(time(NULL));  // Seed random number generator
    Planet planets[MAX_PLANETS];
    Spaceship ship;

    strcpy(ship.name, "Star Voyager");
    ship.fuel = 500; // Starting fuel
    ship.health = 100; // Starting health
    ship.current_planet = 0; // Assume starting on the first planet

    initialize_planets(planets, MAX_PLANETS);

    int choice = 0;
    while (1) {
        printf("\n=== Space Adventure ===\n");
        printf("1. Travel to a Planet\n");
        printf("2. Scavenge Resources\n");
        printf("3. Repair Spaceship\n");
        printf("4. View Ship Status\n");
        printf("5. Exit\n");

        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Available planets to travel to:\n");
            for (int i = 0; i < MAX_PLANETS; i++) {
                printf("%d. %s (Distance: %d)\n", i + 1, planets[i].name, planets[i].distance);
            }
            printf("Which planet would you like to travel to? (1-%d): ", MAX_PLANETS);
            int planet_choice;
            scanf("%d", &planet_choice);
            if (planet_choice >= 1 && planet_choice <= MAX_PLANETS) {
                travel_to_planet(&ship, planets[planet_choice - 1]);
            } else {
                printf("Invalid planet choice!\n");
            }
        } else if (choice == 2) {
            printf("Currently on Planet: %s\n", planets[ship.current_planet].name);
            scavenge_resources(&ship, planets[ship.current_planet]);
        } else if (choice == 3) {
            repair_spaceship(&ship);
        } else if (choice == 4) {
            printf("\n=== Spaceship Status ===\n");
            printf("Name: %s\n", ship.name);
            printf("Fuel: %d\n", ship.fuel);
            printf("Health: %d\n", ship.health);
            printf("Current Planet: %s\n\n", planets[ship.current_planet].name);
        } else if (choice == 5) {
            printf("Thanks for playing Space Adventure!\n");
            break;
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}