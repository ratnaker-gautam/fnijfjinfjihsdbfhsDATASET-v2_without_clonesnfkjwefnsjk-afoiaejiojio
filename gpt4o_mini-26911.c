//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_TREASURES 7

typedef struct {
    char name[20];
    int treasureCount;
    char treasures[MAX_TREASURES][30];
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphor");
    planets[0].treasureCount = 3;
    strcpy(planets[0].treasures[0], "Rare Crystals");
    strcpy(planets[0].treasures[1], "Ancient Alien Artifact");
    strcpy(planets[0].treasures[2], "Stardust");

    strcpy(planets[1].name, "Klethon");
    planets[1].treasureCount = 2;
    strcpy(planets[1].treasures[0], "Klethite");
    strcpy(planets[1].treasures[1], "Mind Control Device");

    strcpy(planets[2].name, "Xenon");
    planets[2].treasureCount = 5;
    strcpy(planets[2].treasures[0], "Xenonian Gold");
    strcpy(planets[2].treasures[1], "Teleportation Crystal");
    strcpy(planets[2].treasures[2], "Space Gummy Bears");
    strcpy(planets[2].treasures[3], "Quantum Energy Pack");
    strcpy(planets[2].treasures[4], "Xeno Plant");

    strcpy(planets[3].name, "Menthor");
    planets[3].treasureCount = 4;
    strcpy(planets[3].treasures[0], "Gravity-Defying Boots");
    strcpy(planets[3].treasures[1], "Sonic Wave Emitter");
    strcpy(planets[3].treasures[2], "Hyperdrive Engine");
    strcpy(planets[3].treasures[3], "Time-Space Map");

    strcpy(planets[4].name, "Nyx");
    planets[4].treasureCount = 1;
    strcpy(planets[4].treasures[0], "Legendary Orb of Power");
}

void explorePlanet(Planet planet) {
    printf("You've landed on %s!\n", planet.name);
    printf("Treasures available:\n");
    for (int i = 0; i < planet.treasureCount; i++) {
        printf(" - %s\n", planet.treasures[i]);
    }
    printf("Which treasure will you collect? (Enter 1 to %d): ", planet.treasureCount);
    
    int choice;
    scanf("%d", &choice);
    
    if (choice > 0 && choice <= planet.treasureCount) {
        printf("Congratulations! You have collected %s from %s!\n", planet.treasures[choice - 1], planet.name);
    } else {
        printf("Invalid choice! You have lost your chance.\n");
    }
}

void displayMenu() {
    printf("Welcome to the Interstellar Space Adventure!\n");
    printf("Choose a galaxy to explore:\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    int playAgain = 1;
    while (playAgain) {
        displayMenu();
        for (int i = 0; i < MAX_PLANETS; i++) {
            printf("%d. %s\n", i + 1, planets[i].name);
        }

        printf("Enter planet number to explore (1 to %d): ", MAX_PLANETS);
        int planetChoice;
        scanf("%d", &planetChoice);

        if (planetChoice > 0 && planetChoice <= MAX_PLANETS) {
            explorePlanet(planets[planetChoice - 1]);
        } else {
            printf("Invalid planet number! Try again.\n");
        }

        printf("Would you like to explore another planet? (1 for Yes, 0 for No): ");
        scanf("%d", &playAgain);
    }

    printf("Thank you for playing! Safe travels through the galaxies!\n");

    return 0;
}