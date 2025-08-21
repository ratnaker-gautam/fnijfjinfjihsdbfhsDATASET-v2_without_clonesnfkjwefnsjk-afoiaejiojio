//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_DOCKS 3
#define MAX_CREW 5
#define MAX_INVENTORY 10

typedef struct {
    char name[30];
    char type[20];
    int resources;
} Planet;

typedef struct {
    char name[30];
    int health;
    int fuel;
    int inventory[MAX_INVENTORY];
    int inventory_count;
} Spaceship;

typedef struct {
    Planet planets[MAX_PLANETS];
    int planet_count;
} Galaxy;

void initialize_galaxy(Galaxy* galaxy) {
    galaxy->planet_count = 5;  // For simplicity, we set a fixed number of planets

    strcpy(galaxy->planets[0].name, "Rustus Prime");
    strcpy(galaxy->planets[0].type, "Desolate");
    galaxy->planets[0].resources = 500;

    strcpy(galaxy->planets[1].name, "Radiated Haven");
    strcpy(galaxy->planets[1].type, "Toxic");
    galaxy->planets[1].resources = 300;

    strcpy(galaxy->planets[2].name, "Fractured Earth");
    strcpy(galaxy->planets[2].type, "Ruins");
    galaxy->planets[2].resources = 200;

    strcpy(galaxy->planets[3].name, "Abyssal Depths");
    strcpy(galaxy->planets[3].type, "Water");
    galaxy->planets[3].resources = 400;

    strcpy(galaxy->planets[4].name, "Forgotten Skies");
    strcpy(galaxy->planets[4].type, "Air");
    galaxy->planets[4].resources = 600;
}

void initialize_spaceship(Spaceship* ship) {
    strcpy(ship->name, "The Wanderer");
    ship->health = 100;
    ship->fuel = 100;
    ship->inventory_count = 0;
}

void explore_planet(Galaxy* galaxy, int index, Spaceship* ship) {
    if (index >= galaxy->planet_count) {
        printf("Invalid planet index!\n");
        return;
    }
    if (ship->fuel <= 0) {
        printf("Not enough fuel to explore!\n");
        return;
    }
    
    ship->fuel -= 10;  // Decrease fuel for exploring
    printf("Exploring %s... Type: %s\n", galaxy->planets[index].name, galaxy->planets[index].type);
    printf("Found resources: %d\n", galaxy->planets[index].resources);

    // Simulate collecting resources
    if (ship->inventory_count < MAX_INVENTORY) {
        ship->inventory[ship->inventory_count++] = galaxy->planets[index].resources;
        galaxy->planets[index].resources = 0; // Resources are collected
    } else {
        printf("Inventory full! Cannot collect more resources.\n");
    }
}

void display_status(Spaceship* ship) {
    printf("Spaceship Name: %s\n", ship->name);
    printf("Health: %d\n", ship->health);
    printf("Fuel: %d\n", ship->fuel);
    printf("Inventory: ");
    for (int i = 0; i < ship->inventory_count; i++) {
        printf("%d ", ship->inventory[i]);
    }
    printf("\n");
}

void display_planets(Galaxy* galaxy) {
    printf("Available Planets:\n");
    for (int i = 0; i < galaxy->planet_count; i++) {
        printf("%d. %s (%s) - Resources: %d\n", i, galaxy->planets[i].name, galaxy->planets[i].type, galaxy->planets[i].resources);
    }
}

int main() {
    Galaxy galaxy;
    Spaceship ship;
    int choice, planet_index;

    srand(time(NULL));
    initialize_galaxy(&galaxy);
    initialize_spaceship(&ship);

    printf("Welcome to the Post-Apocalyptic Space Adventure!\n");

    while (1) {
        display_status(&ship);
        display_planets(&galaxy);
        
        printf("Choose a planet to explore (or -1 to exit): ");
        scanf("%d", &planet_index);

        if (planet_index == -1) {
            printf("Ending the adventure...\n");
            break;
        }

        explore_planet(&galaxy, planet_index, &ship);
        printf("\n");
    }

    return 0;
}