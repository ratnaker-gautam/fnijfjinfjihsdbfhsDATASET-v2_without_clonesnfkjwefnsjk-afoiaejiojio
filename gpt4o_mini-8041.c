//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLANETS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    char description[200];
    int resources;
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int fuel;
    int resources_collected;
    int visited_planets;
} Spaceship;

void initialize_planet(Planet *planet, const char *name, const char *description, int resources) {
    strncpy(planet->name, name, NAME_LENGTH);
    strncpy(planet->description, description, 200);
    planet->resources = resources;
}

void initialize_spaceship(Spaceship *ship, const char *name, int fuel) {
    strncpy(ship->name, name, NAME_LENGTH);
    ship->fuel = fuel;
    ship->resources_collected = 0;
    ship->visited_planets = 0;
}

void display_planet_info(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Description: %s\n", planet->description);
    printf("Resources Available: %d\n", planet->resources);
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel > 0) {
        ship->fuel--;
        ship->visited_planets++;
        printf("Traveling to %s...\n", planet->name);
        display_planet_info(planet);
        ship->resources_collected += planet->resources;
        planet->resources = 0; // Resources collected, set to zero
        printf("Collected resources from %s. Total resources now: %d\n", planet->name, ship->resources_collected);
    } else {
        printf("Not enough fuel to travel!\n");
    }
}

void display_spaceship_status(Spaceship *ship) {
    printf("\nSpaceship Status:\n");
    printf("Name: %s\n", ship->name);
    printf("Fuel Level: %d\n", ship->fuel);
    printf("Total Resources Collected: %d\n", ship->resources_collected);
    printf("Visited Planets: %d\n", ship->visited_planets);
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship spaceship;

    // Initialize planets
    initialize_planet(&planets[0], "Gliese 581g", "A planet in the habitable zone of its star.", 50);
    initialize_planet(&planets[1], "Kepler-186f", "Earth-sized and located in the habitable zone.", 30);
    initialize_planet(&planets[2], "Proxima Centauri b", "A potential candidate for life being close to its star.", 40);
    initialize_planet(&planets[3], "TRAPPIST-1 e", "Believed to have surface water.", 20);
    initialize_planet(&planets[4], "LHS 1140 b", "Earth-size exoplanet located in the habitable zone.", 60);

    // Initialize spaceship
    initialize_spaceship(&spaceship, "Star Explorer", 3);

    // Game loop
    int choice;
    do {
        display_spaceship_status(&spaceship);
        printf("\nChoose a planet to explore (1-5) or 0 to exit:\n");
        printf("1. %s\n", planets[0].name);
        printf("2. %s\n", planets[1].name);
        printf("3. %s\n", planets[2].name);
        printf("4. %s\n", planets[3].name);
        printf("5. %s\n", planets[4].name);
        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice > 0 && choice <= 5) {
            travel_to_planet(&spaceship, &planets[choice - 1]);
        } else if (choice == 0) {
            printf("Ending the adventure. Safe travels!\n");
        } else {
            printf("Invalid choice. Please select a valid option!\n");
        }

        printf("\n");
    } while (choice != 0);

    return 0;
}