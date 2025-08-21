//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance; // Distance from Earth in light-years
    char resources[MAX_NAME_LENGTH];
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float fuel; // Fuel percentage
    float speed; // Speed in light-years per year
} Spaceship;

Planet create_planet(const char *name, float distance, const char *resources) {
    Planet planet;
    strncpy(planet.name, name, MAX_NAME_LENGTH);
    planet.distance = distance;
    strncpy(planet.resources, resources, MAX_NAME_LENGTH);
    return planet;
}

Spaceship create_spaceship(const char *name, float fuel, float speed) {
    Spaceship ship;
    strncpy(ship.name, name, MAX_NAME_LENGTH);
    ship.fuel = fuel;
    ship.speed = speed;
    return ship;
}

void display_planet(Planet planet) {
    printf("Planet Name: %s\n", planet.name);
    printf("Distance: %.2f light-years\n", planet.distance);
    printf("Resources Available: %s\n\n", planet.resources);
}

void display_spaceship(Spaceship ship) {
    printf("Spaceship Name: %s\n", ship.name);
    printf("Fuel: %.2f%%\n", ship.fuel);
    printf("Speed: %.2f light-years/year\n\n", ship.speed);
}

void explore_planets(Spaceship *ship, Planet planets[], int planet_count) {
    for (int i = 0; i < planet_count; i++) {
        if (ship->fuel <= 0) {
            printf("Not enough fuel to continue traveling!\n");
            return;
        }
        printf("Traveling to %s...\n", planets[i].name);
        ship->fuel -= planets[i].distance / ship->speed * 100; // Decrease fuel based on distance traveled
        if (ship->fuel < 0) {
            printf("You ran out of fuel on your way to %s!\n", planets[i].name);
            return;
        }
        printf("Arrived at %s!\n", planets[i].name);
        display_planet(planets[i]);
    }
}

int main() {
    srand(time(0));
    
    Planet planets[MAX_PLANETS] = {
        create_planet("Zargon", 4.2, "Water, Minerals"),
        create_planet("Xylon", 8.7, "Gems, Metal"),
        create_planet("Helios", 1.3, "Oxygen, Organic Life"),
        create_planet("Triton", 5.1, "Energy Crystals"),
        create_planet("Nebulon", 12.3, "Unobtainium")
    };
    
    Spaceship ships[MAX_SHIPS] = {
        create_spaceship("Starfighter", 100.0, 0.5),
        create_spaceship("Galactic Cruiser", 80.0, 0.3),
        create_spaceship("Cosmic Explorer", 90.0, 0.4)
    };

    printf("Welcome to the Interstellar Exploration Program!\n");
    printf("Choose your spaceship:\n");
    
    for (int i = 0; i < MAX_SHIPS; i++) {
        display_spaceship(ships[i]);
    }

    int choice;
    printf("Enter the number of your chosen spaceship (0-%d): ", MAX_SHIPS - 1);
    scanf("%d", &choice);
    
    if (choice < 0 || choice >= MAX_SHIPS) {
        printf("Invalid choice. Defaulting to Starfighter.\n");
        choice = 0;
    }
    
    Spaceship selected_ship = ships[choice];
    
    printf("You have selected: ");
    display_spaceship(selected_ship);
    
    printf("Embarking on your journey to explore the universe...\n");
    explore_planets(&selected_ship, planets, MAX_PLANETS);
    
    printf("Journey Complete. Fuel left: %.2f%%\n", selected_ship.fuel);
    
    return 0;
}