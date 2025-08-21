//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 10

typedef struct {
    char name[30];
    float distance; // distance from the starting point
    float resources; // resource score from 0.0 to 100.0
} Planet;

typedef struct {
    char ship_name[30];
    float fuel; // in light-years
    float distance_traveled;
} Spaceship;

void initialize_planets(Planet planets[], int count) {
    const char *planet_names[] = {
        "Zypheron", "Voltar", "Quasar", "Xenon", "Cryon",
        "Terra Nova", "Nebulon", "Galactica", "Andromeda", "Cosmonia"
    };
    
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].distance = (float)(rand() % 1001); // Distance 0-1000 light-years
        planets[i].resources = (float)(rand() % 101); // Resources 0-100%
    }
}

void display_planets(Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf(" [%d] %s - Distance: %.2f light-years, Resources: %.2f%%\n",
               i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void display_spaceship_status(Spaceship *ship) {
    printf("\nSpaceship Status:\n");
    printf(" Ship Name: %s\n", ship->ship_name);
    printf(" Fuel Remaining: %.2f light-years\n", ship->fuel);
    printf(" Distance Traveled: %.2f light-years\n\n", ship->distance_traveled);
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ship;
    int selected_planet = 0;
    char choice;

    strcpy(ship.ship_name, "Star Voyager");
    ship.fuel = 100.0; // Start with 100 light-years of fuel
    ship.distance_traveled = 0.0;

    initialize_planets(planets, MAX_PLANETS);

    while (1) {
        display_spaceship_status(&ship);
        display_planets(planets, MAX_PLANETS);
        
        printf("Choose a planet to travel to (1-%d) or 'q' to quit: ", MAX_PLANETS);
        scanf(" %c", &choice);

        if (choice == 'q') {
            printf("Thanks for playing! Safe travels!\n");
            break;   
        }

        selected_planet = choice - '1';
        if (selected_planet < 0 || selected_planet >= MAX_PLANETS) {
            printf("Invalid selection. Please choose a number between 1 and %d.\n", MAX_PLANETS);
            continue;
        }

        float required_fuel = planets[selected_planet].distance;
        
        if (ship.fuel < required_fuel) {
            printf("Not enough fuel to reach %s. You need %.2f more light-years.\n", 
                   planets[selected_planet].name, required_fuel - ship.fuel);
            continue;
        }

        // Fuel consumption and distance update
        ship.fuel -= required_fuel;
        ship.distance_traveled += required_fuel;
        
        printf("Traveling to %s...\n", planets[selected_planet].name);
        sleep(2); // Simulate travel time

        printf("Arrived at %s!\n", planets[selected_planet].name);
        printf("You found %.2f%% resources on this planet!\n",
               planets[selected_planet].resources);
        printf("Fuel Remaining: %.2f light-years\n\n", ship.fuel);
    }

    return 0;
}