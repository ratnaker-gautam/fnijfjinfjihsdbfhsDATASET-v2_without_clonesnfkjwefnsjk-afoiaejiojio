//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 10
#define MAX_COMMANDS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // Distance from the starting planet
    int resources; // Amount of resources
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int resources;
} Spaceship;

Planet planets[MAX_PLANETS];
Spaceship ships[MAX_SHIPS];
int shipCount = 0;
int planetCount = 0;

void initializePlanets() {
    strcpy(planets[0].name, "Zyphor");
    planets[0].distance = 10;
    planets[0].resources = 500;
    
    strcpy(planets[1].name, "Voltra");
    planets[1].distance = 15;
    planets[1].resources = 300;
    
    strcpy(planets[2].name, "Xenthos");
    planets[2].distance = 25;
    planets[2].resources = 600;
    
    strcpy(planets[3].name, "Nerath");
    planets[3].distance = 30;
    planets[3].resources = 200;
    
    strcpy(planets[4].name, "Helios");
    planets[4].distance = 50;
    planets[4].resources = 1000;

    planetCount = MAX_PLANETS;
}

void createSpaceship(char *name, int fuel) {
    if (shipCount < MAX_SHIPS) {
        strcpy(ships[shipCount].name, name);
        ships[shipCount].fuel = fuel;
        ships[shipCount].resources = 0;
        shipCount++;
    } else {
        printf("Maximum number of ships reached!\n");
    }
}

void displayPlanets() {
    printf("Available Planets:\n");
    for (int i = 0; i < planetCount; i++) {
        printf("%d: %s, Distance: %d, Resources: %d\n", 
               i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void displayShips() {
    printf("Available Spaceships:\n");
    for (int i = 0; i < shipCount; i++) {
        printf("%d: %s, Fuel: %d, Resources: %d\n", 
               i + 1, ships[i].name, ships[i].fuel, ships[i].resources);
    }
}

void travelToPlanet(int shipIndex, int planetIndex) {
    if (shipIndex < 0 || shipIndex >= shipCount || planetIndex < 0 || planetIndex >= planetCount) {
        printf("Invalid ship or planet selection.\n");
        return;
    }

    Spaceship *ship = &ships[shipIndex];
    Planet *planet = &planets[planetIndex];

    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        ship->resources += planet->resources;
        planet->resources = 0; // Resources collected
        printf("%s traveled to %s and collected resources. Remaining fuel: %d\n", 
               ship->name, planet->name, ship->fuel);
    } else {
        printf("Not enough fuel to travel to %s.\n", planet->name);
    }
}

void gameLoop() {
    int command;
    char shipName[MAX_NAME_LENGTH];
    int fuel;

    printf("Welcome to the Galactic Exploration!\n");
    
    // Create a spaceship
    printf("Enter your spaceship name: ");
    scanf("%s", shipName);
    printf("Enter initial fuel amount: ");
    scanf("%d", &fuel);
    createSpaceship(shipName, fuel);

    // Main game loop
    while (1) {
        printf("\n=== COMMAND MENU ===\n");
        printf("1. Display planets\n");
        printf("2. Display ships\n");
        printf("3. Travel to planet\n");
        printf("4. Exit\n");
        printf("====================\n");
        printf("Enter your choice: ");
        scanf("%d", &command);

        switch (command) {
            case 1:
                displayPlanets();
                break;
            case 2:
                displayShips();
                break;
            case 3: {
                int shipIndex, planetIndex;
                displayShips();
                printf("Select your spaceship (1 to %d): ", shipCount);
                scanf("%d", &shipIndex);
                printf("Select a planet (1 to %d): ", planetCount);
                scanf("%d", &planetIndex);
                travelToPlanet(shipIndex - 1, planetIndex - 1);
                break;
            }
            case 4:
                printf("Exiting the game. Safe travels, explorer!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initializePlanets();
    gameLoop();
    return 0;
}