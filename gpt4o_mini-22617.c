//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3

typedef struct {
    char name[30];
    int fuel;
    int health;
    int damage;
} Spaceship;

typedef struct {
    char name[30];
    int distance;
    int resources;
} Planet;

void initialize_spaceships(Spaceship ships[]) {
    strcpy(ships[0].name, "Star Runner");
    ships[0].fuel = 100;
    ships[0].health = 100;
    ships[0].damage = 20;

    strcpy(ships[1].name, "Galactic Voyager");
    ships[1].fuel = 150;
    ships[1].health = 80;
    ships[1].damage = 25;

    strcpy(ships[2].name, "Cosmic Explorer");
    ships[2].fuel = 120;
    ships[2].health = 90;
    ships[2].damage = 15;
}

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Zylox");
    planets[0].distance = 50;
    planets[0].resources = 300;

    strcpy(planets[1].name, "Garnox");
    planets[1].distance = 30;
    planets[1].resources = 200;

    strcpy(planets[2].name, "Frothin");
    planets[2].distance = 80;
    planets[2].resources = 350;

    strcpy(planets[3].name, "Luxar");
    planets[3].distance = 60;
    planets[3].resources = 150;

    strcpy(planets[4].name, "Vortex");
    planets[4].distance = 90;
    planets[4].resources = 400;
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel < planet->distance) {
        printf("%s does not have enough fuel to travel to %s!\n", ship->name, planet->name);
        return;
    }

    ship->fuel -= planet->distance;
    printf("Traveling to %s... Arrived!\n", planet->name);
    printf("Resources available: %d\n", planet->resources);
}

void collect_resources(Spaceship *ship, Planet *planet) {
    if (planet->resources <= 0) {
        printf("No resources left to collect on %s!\n", planet->name);
        return;
    }

    printf("Collecting resources from %s...\n", planet->name);
    ship->fuel += planet->resources;
    printf("Collected %d fuel. Current fuel: %d\n", planet->resources, ship->fuel);
    planet->resources = 0;
}

void battle(Spaceship *ship) {
    int enemy_strength = rand() % 40 + 10; // Random enemy strength between 10 and 50
    printf("Enemy ship attacks with strength: %d!\n", enemy_strength);

    ship->health -= enemy_strength;
    if (ship->health <= 0) {
        printf("%s has been destroyed!\n", ship->name);
        exit(0); // End game
    } else {
        printf("%s survived! Current health: %d\n", ship->name, ship->health);
    }
}

void display_menu(Spaceship *ship, Planet planets[]) {
    printf("\n*** Space Adventure Menu ***\n");
    printf("1. Travel\n");
    printf("2. Collect Resources\n");
    printf("3. Battle\n");
    printf("4. Exit\n");
    printf("Current spaceship: %s, Fuel: %d, Health: %d\n", ship->name, ship->fuel, ship->health);
    printf("Choose an option: ");
}

int main() {
    srand(time(NULL));
    Spaceship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];
    int choice, ship_choice, planet_choice;

    initialize_spaceships(ships);
    initialize_planets(planets);

    printf("Welcome to the Space Adventure!\n");

    ship_choice = 0;
    printf("Select your spaceship (0 - Star Runner, 1 - Galactic Voyager, 2 - Cosmic Explorer): ");
    scanf("%d", &ship_choice);
    Spaceship *selected_ship = &ships[ship_choice];

    while (1) {
        display_menu(selected_ship, planets);
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Select planet (0 - Zylox, 1 - Garnox, 2 - Frothin, 3 - Luxar, 4 - Vortex): ");
            scanf("%d", &planet_choice);
            travel_to_planet(selected_ship, &planets[planet_choice]);
        } else if (choice == 2) {
            printf("Select planet (0 - Zylox, 1 - Garnox, 2 - Frothin, 3 - Luxar, 4 - Vortex): ");
            scanf("%d", &planet_choice);
            collect_resources(selected_ship, &planets[planet_choice]);
        } else if (choice == 3) {
            battle(selected_ship);
        } else if (choice == 4) {
            printf("Exiting the game. Safe travels, space explorer!\n");
            break;
        } else {
            printf("Invalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}