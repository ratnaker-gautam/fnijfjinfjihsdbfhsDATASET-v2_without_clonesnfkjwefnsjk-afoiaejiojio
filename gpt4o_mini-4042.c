//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 30
#define MAX_EVENT_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char event[MAX_EVENT_LENGTH];
    int resources;
    int distance;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int resources;
    int position;
} Spaceship;

void init_planets(Planet planets[], int size) {
    const char *names[] = {"Zorath", "Galacton", "Nebula", "Quasar", "Auroria", 
                           "Xenon", "Vortex", "Andromeda", "Pulsar", "Celestis"};
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        strncpy(planets[i].name, names[i], MAX_NAME_LENGTH);
        snprintf(planets[i].event, MAX_EVENT_LENGTH, "Discovered an ancient artifact during exploration at %s.", planets[i].name);
        planets[i].resources = rand() % 100 + 50; // Random resources between 50 and 150
        planets[i].distance = (rand() % 10 + 1) * 10; // Random distance (10, 20, ... 100)
    }
}

void display_planet_info(Planet planet) {
    printf("Planet: %s\nEvent: %s\nResources: %d\nDistance: %d light years\n\n",
           planet.name, planet.event, planet.resources, planet.distance);
}

void init_spaceship(Spaceship *ship, const char *name) {
    strncpy(ship->name, name, MAX_NAME_LENGTH);
    ship->fuel = 100; // Starting fuel
    ship->resources = 0; // Starting resources
    ship->position = 0; // Start at home base
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        ship->position++;
        printf("%s is traveling to %s...\n", ship->name, planet->name);
        printf("Arrived at %s! Event: %s\n", planet->name, planet->event);
        printf("Gathering resources...\n");
        ship->resources += planet->resources;
        printf("Resources collected: %d\n", planet->resources);
    } else {
        printf("Not enough fuel to travel to %s!\n", planet->name);
    }
}

void display_spaceship_info(Spaceship ship) {
    printf("Spaceship: %s\nFuel: %d\nResources: %d\nPosition: %d\n\n",
           ship.name, ship.fuel, ship.resources, ship.position);
}

int main() {
    Planet planets[MAX_PLANETS];
    init_planets(planets, MAX_PLANETS);

    Spaceship ship;
    init_spaceship(&ship, "Starlight Explorer");

    char command[50];
    
    while (1) {
        printf("Current spaceship status:\n");
        display_spaceship_info(ship);

        printf("Planets available:\n");
        for (int i = 0; i < MAX_PLANETS; i++) {
            display_planet_info(planets[i]);
        }

        printf("Enter the name of the planet to travel to or 'exit' to quit: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Ending the adventure. Safe travels, captain!\n");
            break;
        }

        int found = 0;
        for (int i = 0; i < MAX_PLANETS; i++) {
            if (strcmp(command, planets[i].name) == 0) {
                travel_to_planet(&ship, &planets[i]);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Unknown planet: %s. Please try again.\n", command);
        }
    }

    return 0;
}