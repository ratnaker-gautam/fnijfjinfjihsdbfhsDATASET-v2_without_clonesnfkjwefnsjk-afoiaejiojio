//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SPACESHIPS 3
#define MAX_BATTLESHIPS 5
#define MAX_NAME_LENGTH 30
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int distance; // Distance from the current location
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int speed;
} Spaceship;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int firepower;
    int armor;
} Battleship;

void initializePlanets(Planet planets[]) {
    const char* names[MAX_PLANETS] = {"Alderaan", "Hoth", "Tatooine", "Kashyyyk", "Dagobah"};
    srand(time(0));
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].resources = rand() % 100 + 1; // Random resources from 1 to 100
        planets[i].distance = rand() % 100 + 1;  // Random distance from 1 to 100
    }
}

void initializeShips(Spaceship spaceships[], Battleship battleships[]) {
    const char* spaceshipNames[MAX_SPACESHIPS] = {"Falcon", "Starfighter", "X-Wing"};
    const char* battleshipNames[MAX_BATTLESHIPS] = {"Destroyer", "Cruiser", "Battleship", "Dreadnought", "Carrier"};
    
    for (int i = 0; i < MAX_SPACESHIPS; i++) {
        strcpy(spaceships[i].name, spaceshipNames[i]);
        spaceships[i].fuel = rand() % 100 + 1; // Fuel from 1 to 100
        spaceships[i].speed = rand() % 20 + 10; // Speed from 10 to 30
    }

    for (int i = 0; i < MAX_BATTLESHIPS; i++) {
        strcpy(battleships[i].name, battleshipNames[i]);
        battleships[i].firepower = rand() % 50 + 1; // Firepower from 1 to 50
        battleships[i].armor = rand() % 50 + 1;     // Armor from 1 to 50
    }
}

void displayPlanets(const Planet planets[]) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s - Resources: %d, Distance: %d\n", 
                i + 1, planets[i].name, planets[i].resources, planets[i].distance);
    }
}

void displayShips(const Spaceship spaceships[], const Battleship battleships[]) {
    printf("Available Spaceships:\n");
    for (int i = 0; i < MAX_SPACESHIPS; i++) {
        printf("%d. %s - Fuel: %d, Speed: %d\n", 
                i + 1, spaceships[i].name, spaceships[i].fuel, spaceships[i].speed);
    }

    printf("Available Battleships:\n");
    for (int i = 0; i < MAX_BATTLESHIPS; i++) {
        printf("%d. %s - Firepower: %d, Armor: %d\n", 
                i + 1, battleships[i].name, battleships[i].firepower, battleships[i].armor);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        printf("Traveling to %s... You have %d fuel left.\n", planet->name, ship->fuel);
    } else {
        printf("Not enough fuel to travel to %s. You have %d fuel.\n", planet->name, ship->fuel);
    }
}

void battle(Battleship *attacker, Battleship *defender) {
    printf("Battle started between %s and %s!\n", attacker->name, defender->name);
    defender->armor -= attacker->firepower;
    if (defender->armor <= 0) {
        printf("%s has been destroyed!\n", defender->name);
    } else {
        printf("%s has %d armor left.\n", defender->name, defender->armor);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship spaceships[MAX_SPACESHIPS];
    Battleship battleships[MAX_BATTLESHIPS];

    initializePlanets(planets);
    initializeShips(spaceships, battleships);
    
    char command[MAX_COMMAND_LENGTH];
    int choice;

    while (1) {
        displayPlanets(planets);
        displayShips(spaceships, battleships);

        printf("Enter spaceship number to travel or 0 to quit: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        choice = atoi(command);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= MAX_SPACESHIPS) {
            printf("Choose a planet to travel to (1-%d): ", MAX_PLANETS);
            fgets(command, MAX_COMMAND_LENGTH, stdin);
            int planetChoice = atoi(command);

            if (planetChoice > 0 && planetChoice <= MAX_PLANETS) {
                travelToPlanet(&spaceships[choice - 1], &planets[planetChoice - 1]);
            } else {
                printf("Invalid planet choice.\n");
            }
        } else {
            printf("Invalid spaceship choice.\n");
        }

        printf("Would you like to initiate a battle? (1-Yes, 0-No): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        choice = atoi(command);
        if (choice == 1) {
            printf("Choose your battleship (1-%d): ", MAX_BATTLESHIPS);
            fgets(command, MAX_COMMAND_LENGTH, stdin);
            int attackerChoice = atoi(command);
            printf("Choose opponent battleship (1-%d): ", MAX_BATTLESHIPS);
            fgets(command, MAX_COMMAND_LENGTH, stdin);
            int defenderChoice = atoi(command);

            if (attackerChoice > 0 && attackerChoice <= MAX_BATTLESHIPS &&
                defenderChoice > 0 && defenderChoice <= MAX_BATTLESHIPS) {
                battle(&battleships[attackerChoice - 1], &battleships[defenderChoice - 1]);
            } else {
                printf("Invalid battleship choice.\n");
            }
        }
    }

    printf("Thank you for playing the Space Adventure!\n");
    return 0;
}