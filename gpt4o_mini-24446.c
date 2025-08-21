//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHIPS 10
#define MAX_PLANETS 5

typedef struct {
    char name[20];
    int health;
    int power;
    int speed;
} Spaceship;

typedef struct {
    char name[20];
    int resources;
    int dangerLevel;
} Planet;

void initializeSpaceships(Spaceship ships[]) {
    for (int i = 0; i < MAX_SHIPS; i++) {
        snprintf(ships[i].name, sizeof(ships[i].name), "Ship%d", i + 1);
        ships[i].health = rand() % 100 + 1; // Health in range 1-100
        ships[i].power = rand() % 50 + 1;   // Power in range 1-50
        ships[i].speed = rand() % 30 + 1;   // Speed in range 1-30
    }
}

void initializePlanets(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet%d", i + 1);
        planets[i].resources = rand() % 500 + 50;  // Resources in range 50-500
        planets[i].dangerLevel = rand() % 10 + 1;  // Danger level in range 1-10
    }
}

void printSpaceships(Spaceship ships[]) {
    printf("Available Spaceships:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("%s | Health: %d | Power: %d | Speed: %d\n", 
                ships[i].name, ships[i].health, ships[i].power, ships[i].speed);
    }
    printf("\n");
}

void printPlanets(Planet planets[]) {
    printf("Discovered Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%s | Resources: %d | Danger Level: %d\n", 
                planets[i].name, planets[i].resources, planets[i].dangerLevel);
    }
    printf("\n");
}

void explorePlanet(Spaceship* ship, Planet* planet) {
    printf("%s is exploring %s...\n", ship->name, planet->name);
    
    if (planet->dangerLevel < ship->power) {
        printf("Successful exploration! %s retrieved %d resources.\n",
               ship->name, planet->resources);
    } else {
        printf("Exploration failed! %s's health is reduced by 20.\n",
               ship->name);
        ship->health -= 20;
    }
}

void spaceAdventure() {
    Spaceship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];
    srand(time(NULL));

    initializeSpaceships(ships);
    initializePlanets(planets);

    printSpaceships(ships);
    printPlanets(planets);
    
    for (int i = 0; i < MAX_SHIPS; i++) {
        for (int j = 0; j < MAX_PLANETS; j++) {
            explorePlanet(&ships[i], &planets[j]);
        }
    }

    printf("Final Status of Spaceships:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("%s | Health: %d\n", ships[i].name, ships[i].health);
    }
}

int main() {
    spaceAdventure();
    return 0;
}