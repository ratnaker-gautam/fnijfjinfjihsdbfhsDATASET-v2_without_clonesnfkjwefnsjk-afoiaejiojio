//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    float distance; // distance from Earth in light years
    int resources;  // resource level (0 to 100)
    int inhabited;  // 1 if inhabited, 0 if not
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    float fuel; // fuel available in the spaceship
    int cargo;  // cargo space available
} Spaceship;

void init_planets(Planet planets[]) {
    const char *planet_names[MAX_PLANETS] = { "Zorgon", "Flerb", "Xarxis", "Gnarr", "Bloop" };
    srand(time(NULL));
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strncpy(planets[i].name, planet_names[i], NAME_LENGTH);
        planets[i].distance = (rand() % 100) + 1; // Random distance between 1 to 100 light years
        planets[i].resources = rand() % 101; // Random resources from 0% to 100%
        planets[i].inhabited = rand() % 2; // Randomly inhabited or not
    }
}

void display_planet_info(Planet planet) {
    printf("Planet: %s\n", planet.name);
    printf("Distance: %.2f light years\n", planet.distance);
    printf("Resources: %d%%\n", planet.resources);
    printf("Inhabited: %s\n", planet.inhabited ? "Yes" : "No");
    printf("---------------------\n");
}

void explore_planet(Spaceship *spaceship, Planet *planet) {
    if (spaceship->fuel <= 0) {
        printf("Not enough fuel to explore!\n");
        return;
    }

    spaceship->fuel -= 10; // Decrease fuel by 10 for exploration
    printf("Exploring %s...\n", planet->name);
    
    if (planet->resources > 50) {
        printf("Found abundant resources on %s!\n", planet->name);
        if (spaceship->cargo + planet->resources <= 100) {
            spaceship->cargo += planet->resources; // Collect resources
            printf("Cargo updated: %d\n", spaceship->cargo);
        } else {
            printf("Not enough cargo space to collect all resources!\n");
        }
    } else {
        printf("Resources are low on %s...\n", planet->name);
    }
}

void refuel_spaceship(Spaceship *spaceship) {
    printf("Refueling spaceship...\n");
    spaceship->fuel = 100; // Refuel to 100
    printf("Fuel level: %.1f\n", spaceship->fuel);
}

void travel_to_planet(Spaceship *spaceship, Planet *planet) {
    if (spaceship->fuel < planet->distance) {
        printf("Not enough fuel to travel to %s!\n", planet->name);
        return;
    }

    spaceship->fuel -= planet->distance; // Consume fuel based on distance
    printf("Traveling to %s...\n", planet->name);
    display_planet_info(*planet);
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship spaceship = { "Starship Enterprise", 100, 0 };
    
    init_planets(planets);
    
    int choice;
    do {
        printf("Welcome to the Space Adventure!\n");
        printf("You are aboard the %s.\n", spaceship.name);
        printf("Current Fuel: %.1f\n", spaceship.fuel);
        printf("Current Cargo: %d\n", spaceship.cargo);
        printf("\nPlanets available to explore:\n");
        
        for (int i = 0; i < MAX_PLANETS; i++) {
            printf("%d. ", i + 1);
            display_planet_info(planets[i]);
        }

        printf("Enter planet number to explore (or 0 to exit): ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= MAX_PLANETS) {
            travel_to_planet(&spaceship, &planets[choice - 1]);
            explore_planet(&spaceship, &planets[choice - 1]);
        } else if (choice == 0) {
            printf("Exiting Space Adventure. Safe travels!\n");
            break;
        } else {
            printf("Invalid choice. Please select a valid planet number.\n");
        }

        printf("Do you want to refuel? (1 for Yes, 0 for No): ");
        scanf("%d", &choice);
        if (choice == 1) {
            refuel_spaceship(&spaceship);
        }

        printf("\n");
        
    } while (choice != 0);

    return 0;
}