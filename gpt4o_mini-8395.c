//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ITEMS 3
#define ITEM_NAME_LENGTH 20
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char item[MAX_ITEMS][ITEM_NAME_LENGTH];
    int itemCount;
} Planet;

void initializePlanets(Planet planets[]) {
    const char *planetNames[MAX_PLANETS] = {"Zygor", "Kronos", "Vortex", "Aether", "Nebulon"};
    const char *items[MAX_ITEMS] = {"Space Crystals", "Alien Artifact", "Energy Shield"};
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].itemCount = rand() % (MAX_ITEMS + 1); // Random number of items from 0 to MAX_ITEMS
        
        for (int j = 0; j < planets[i].itemCount; j++) {
            strcpy(planets[i].item[j], items[j]);
        }
    }
}

void displayPlanet(const Planet *planet) {
    printf("Welcome to %s!\n", planet->name);
    if (planet->itemCount > 0) {
        printf("Items available:\n");
        for (int j = 0; j < planet->itemCount; j++) {
            printf(" - %s\n", planet->item[j]);
        }
    } else {
        printf("No items available on this planet!\n");
    }
}

void explorePlanet() {
    printf("You found a mysterious portal! Would you like to explore? (y/n): ");
    char response;
    scanf(" %c", &response);
    if (response == 'y' || response == 'Y') {
        printf("You have successfully explored the planet and found great treasures!\n");
    } else {
        printf("You decided to stay safe. No exploration today.\n");
    }
}

void choosePlanet(Planet planets[]) {
    int choice;
    printf("Choose a planet to explore:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s\n", i + 1, planets[i].name);
    }
    
    printf("Enter the number of your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_PLANETS) {
        printf("Invalid choice. Please choose a number between 1 and %d.\n", MAX_PLANETS);
        return choosePlanet(planets);
    }

    displayPlanet(&planets[choice - 1]);
    explorePlanet();
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Planet planets[MAX_PLANETS];

    initializePlanets(planets);

    printf("Welcome to the Space Adventure Game!\n");
    char playAgain;
    do {
        choosePlanet(planets);
        printf("Would you like to explore another planet? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thank you for playing! Safe travels among the stars!\n");
    return 0;
}