//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 5
#define NAME_LENGTH 20
#define DESCRIPTION_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    char description[DESCRIPTION_LENGTH];
    int distance; // in lightyears
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int technologyLevel; // 1 to 10
} AlienRace;

Planet planets[MAX_PLANETS];
AlienRace alienRaces[MAX_ALIENS];

void initializePlanets() {
    strcpy(planets[0].name, "Zyphonia");
    strcpy(planets[0].description, "A lush green planet with crystal rivers.");
    planets[0].distance = 5;

    strcpy(planets[1].name, "Klystron");
    strcpy(planets[1].description, "A barren planet with frequent sandstorms.");
    planets[1].distance = 10;

    strcpy(planets[2].name, "Xylon");
    strcpy(planets[2].description, "A planet rich in minerals and gemstones.");
    planets[2].distance = 15;

    strcpy(planets[3].name, "Flaron");
    strcpy(planets[3].description, "A fiery planet with lava rivers flowing.");
    planets[3].distance = 20;

    strcpy(planets[4].name, "Ecliptia");
    strcpy(planets[4].description, "A mysterious planet shrouded in mist.");
    planets[4].distance = 30;

    for (int i = 5; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, NAME_LENGTH, "Planet-%d", i + 1);
        snprintf(planets[i].description, DESCRIPTION_LENGTH, "An unexplored planet with unknown characteristics.");
        planets[i].distance = rand() % 50 + 1; // random distances
    }
}

void initializeAlienRaces() {
    strcpy(alienRaces[0].name, "Zyphorians");
    alienRaces[0].technologyLevel = 9;

    strcpy(alienRaces[1].name, "Klystrons");
    alienRaces[1].technologyLevel = 7;

    strcpy(alienRaces[2].name, "Xylonians");
    alienRaces[2].technologyLevel = 8;

    strcpy(alienRaces[3].name, "Flarons");
    alienRaces[3].technologyLevel = 6;

    strcpy(alienRaces[4].name, "Ecliptians");
    alienRaces[4].technologyLevel = 10;
}

void displayPlanets() {
    printf("\n--- Available Planets ---\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %d: \n", i + 1);
        printf(" Name: %s\n", planets[i].name);
        printf(" Description: %s\n", planets[i].description);
        printf(" Distance: %d lightyears\n\n", planets[i].distance);
    }
}

void displayAlienRaces() {
    printf("\n--- Alien Races ---\n");
    for (int i = 0; i < MAX_ALIENS; i++) {
        printf("Race %d: \n", i + 1);
        printf(" Name: %s\n", alienRaces[i].name);
        printf(" Technology Level: %d\n\n", alienRaces[i].technologyLevel);
    }
}

void interactWithAlien() {
    srand(time(0));
    int randomAlien = rand() % MAX_ALIENS;
    printf("\nYou encounter the %s!\n", alienRaces[randomAlien].name);
    printf("They seem to have a technology level of %d.\n", alienRaces[randomAlien].technologyLevel);
}

void navigateSpace() {
    int choice;
    
    printf("\nWelcome to the Space Adventure!\n");
    displayPlanets();
    printf("Choose a planet to explore (1-%d): ", MAX_PLANETS);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_PLANETS) {
        printf("Invalid choice. Please try again.\n");
        return;
    }

    printf("\nYou've decided to explore %s - %s\n", planets[choice - 1].name, planets[choice - 1].description);
    interactWithAlien();
}

int main() {
    initializePlanets();
    initializeAlienRaces();

    while (1) {
        navigateSpace();
        
        char continueChoice;
        printf("\nDo you wish to navigate again? (y/n): ");
        scanf(" %c", &continueChoice);
        if (continueChoice != 'y') {
            break;
        }
    }

    printf("\nThank you for participating in the Space Adventure!\n");
    return 0;
}