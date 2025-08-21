//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
} Spaceship;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zarthex");
    planets[0].distance = 15;

    strcpy(planets[1].name, "Glythar");
    planets[1].distance = 22;

    strcpy(planets[2].name, "Arcturus");
    planets[2].distance = 30;

    strcpy(planets[3].name, "Xenon");
    planets[3].distance = 45;

    strcpy(planets[4].name, "Cerulean");
    planets[4].distance = 50;
}

void initializeSpaceships(Spaceship ships[]) {
    strcpy(ships[0].name, "Star Voyager");
    ships[0].fuel = 100;

    strcpy(ships[1].name, "Galactic Cruiser");
    ships[1].fuel = 80;

    strcpy(ships[2].name, "Nebula Explorer");
    ships[2].fuel = 120;
}

void displayPlanets(Planet planets[]) {
    printf("Planets available for exploration:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s (Distance: %d LY)\n", i + 1, planets[i].name, planets[i].distance);
    }
}

void displaySpaceships(Spaceship ships[]) {
    printf("Available Spaceships:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("%d. %s (Fuel: %d)\n", i + 1, ships[i].name, ships[i].fuel);
    }
}

int travel(int fuel, int distance) {
    if (fuel < distance) {
        printf("Not enough fuel to reach the destination!\n");
        return 0;
    }
    return fuel - distance;
}

void spaceAdventure() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    int selectedPlanet, selectedShip;

    initializePlanets(planets);
    initializeSpaceships(ships);

    displaySpaceships(ships);
    printf("Select a spaceship (1-%d): ", MAX_SHIPS);
    scanf("%d", &selectedShip);
    selectedShip -= 1;  // Adjust for zero-indexing

    if (selectedShip < 0 || selectedShip >= MAX_SHIPS) {
        printf("Invalid ship selection.\n");
        return;
    }

    displayPlanets(planets);
    printf("Select a planet to travel to (1-%d): ", MAX_PLANETS);
    scanf("%d", &selectedPlanet);
    selectedPlanet -= 1;  // Adjust for zero-indexing

    if (selectedPlanet < 0 || selectedPlanet >= MAX_PLANETS) {
        printf("Invalid planet selection.\n");
        return;
    }

    printf("Traveling to %s...\n", planets[selectedPlanet].name);
    ships[selectedShip].fuel = travel(ships[selectedShip].fuel, planets[selectedPlanet].distance);
    
    if (ships[selectedShip].fuel >= 0) {
        printf("Arrived at %s!\n", planets[selectedPlanet].name);
        printf("Remaining fuel: %d\n", ships[selectedShip].fuel);
    }
}

int main() {
    printf("Welcome to the Space Adventure Game!\n");
    srand(time(NULL));
    
    char choice;
    do {
        spaceAdventure();
        printf("Would you like to go on another adventure? (y/n): ");
        while(getchar() != '\n');  // Clear newline left by scanf
        choice = getchar();
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for playing! Safe travels, space explorer!\n");
    return 0;
}