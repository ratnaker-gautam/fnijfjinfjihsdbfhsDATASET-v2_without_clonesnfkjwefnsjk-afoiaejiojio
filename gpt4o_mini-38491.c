//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SPACESHIPS 10
#define MAX_PLANETS 5
#define MAX_ACTIONS 4
#define SHIP_NAME_LENGTH 20

typedef struct {
    char name[SHIP_NAME_LENGTH];
    int fuel;
    int shields;
    int weapons;
    int speed;
} Spaceship;

typedef struct {
    char name[SHIP_NAME_LENGTH];
    int distance;
    int resources;
} Planet;

void initialize_spaceships(Spaceship spaceships[], int count);
void initialize_planets(Planet planets[], int count);
void display_spaceship_info(Spaceship *ship);
void display_planet_info(Planet *planet);
void travel_to_planet(Spaceship *ship, Planet *planet);
void gather_resources(Spaceship *ship, Planet *planet);
void engage_in_battle(Spaceship *ship, Planet *planet);

int main() {
    srand(time(0)); // Seed for random generation

    Spaceship spaceships[MAX_SPACESHIPS];
    Planet planets[MAX_PLANETS];

    initialize_spaceships(spaceships, MAX_SPACESHIPS);
    initialize_planets(planets, MAX_PLANETS);

    int choice;
    while (1) {
        printf("Choose your spaceship (0 to %d): ", MAX_SPACESHIPS - 1);
        scanf("%d", &choice);
        if (choice < 0 || choice >= MAX_SPACESHIPS) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        Spaceship *player_ship = &spaceships[choice];
        printf("You have chosen %s.\n", player_ship->name);

        while (1) {
            printf("\n1. Display spaceship info\n");
            printf("2. Travel to a planet\n");
            printf("3. Gather resources\n");
            printf("4. Engage in a battle\n");
            printf("5. Exit game\n");
            printf("Select an action: ");
            scanf("%d", &choice);

            if (choice == 1) {
                display_spaceship_info(player_ship);
            } else if (choice == 2) {
                printf("Choose a planet to travel to (0 to %d): ", MAX_PLANETS - 1);
                scanf("%d", &choice);
                if (choice >= 0 && choice < MAX_PLANETS) {
                    travel_to_planet(player_ship, &planets[choice]);
                } else {
                    printf("Invalid planet choice.\n");
                }
            } else if (choice == 3) {
                printf("Choose a planet to gather resources from (0 to %d): ", MAX_PLANETS - 1);
                scanf("%d", &choice);
                if (choice >= 0 && choice < MAX_PLANETS) {
                    gather_resources(player_ship, &planets[choice]);
                } else {
                    printf("Invalid planet choice.\n");
                }
            } else if (choice == 4) {
                printf("Choose a planet to engage in a battle (0 to %d): ", MAX_PLANETS - 1);
                scanf("%d", &choice);
                if (choice >= 0 && choice < MAX_PLANETS) {
                    engage_in_battle(player_ship, &planets[choice]);
                } else {
                    printf("Invalid planet choice.\n");
                }
            } else if (choice == 5) {
                printf("Exiting the game.\n");
                exit(0);
            } else {
                printf("Invalid action. Try again.\n");
            }
        }
    }
    return 0;
}

void initialize_spaceships(Spaceship spaceships[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(spaceships[i].name, SHIP_NAME_LENGTH, "Ship%d", i + 1);
        spaceships[i].fuel = rand() % 100 + 1;
        spaceships[i].shields = rand() % 50 + 1;
        spaceships[i].weapons = rand() % 30 + 1;
        spaceships[i].speed = rand() % 20 + 1;
    }
}

void initialize_planets(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, SHIP_NAME_LENGTH, "Planet%d", i + 1);
        planets[i].distance = rand() % 100 + 1;
        planets[i].resources = rand() % 50 + 1;
    }
}

void display_spaceship_info(Spaceship *ship) {
    printf("Ship Name: %s\n", ship->name);
    printf("Fuel: %d\n", ship->fuel);
    printf("Shields: %d\n", ship->shields);
    printf("Weapons: %d\n", ship->weapons);
    printf("Speed: %d\n", ship->speed);
}

void display_planet_info(Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance from current location: %d\n", planet->distance);
    printf("Available resources: %d\n", planet->resources);
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        printf("Traveling to %s...\n", planet->name);
        display_planet_info(planet);
    } else {
        printf("Not enough fuel to reach %s.\n", planet->name);
    }
}

void gather_resources(Spaceship *ship, Planet *planet) {
    if (ship->fuel > 10) {
        ship->fuel -= 10;
        printf("Gathering resources from %s...\n", planet->name);
        printf("Resources gathered: %d\n", planet->resources);
    } else {
        printf("Not enough fuel to gather resources from %s.\n", planet->name);
    }
}

void engage_in_battle(Spaceship *ship, Planet *planet) {
    printf("Engaging in battle on %s...\n", planet->name);
    int battle_result = rand() % 2; // 0 or 1
    if (battle_result == 1) {
        printf("Battle won! Damage to ship's shields: %d\n", rand() % 20);
        ship->shields -= rand() % 20;
        if (ship->shields < 0) ship->shields = 0;
    } else {
        printf("Battle lost! Your shields are critical.\n");
    }
}