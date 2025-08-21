//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 20
#define MAX_ITEMS 30

// Planet structure
typedef struct {
    char name[20];
    int size;
    int population;
} Planet;

// Alien structure
typedef struct {
    char name[20];
    int strength;
    int intelligence;
} Alien;

// Item structure
typedef struct {
    char name[20];
    int value;
} Item;

void generatePlanets(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        planets[i].name[0] = '\0';
        planets[i].size = rand() % 100;
        planets[i].population = rand() % 100;
    }
}

void generateAliens(Alien aliens[], int numAliens) {
    for (int i = 0; i < numAliens; i++) {
        aliens[i].name[0] = '\0';
        aliens[i].strength = rand() % 100;
        aliens[i].intelligence = rand() % 100;
    }
}

void generateItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        items[i].name[0] = '\0';
        items[i].value = rand() % 100;
    }
}

int main() {
    srand(time(NULL));

    // Initialize the game
    Planet planets[MAX_PLANETS];
    generatePlanets(planets, MAX_PLANETS);

    Alien aliens[MAX_ALIENS];
    generateAliens(aliens, MAX_ALIENS);

    Item items[MAX_ITEMS];
    generateItems(items, MAX_ITEMS);

    // Main game loop
    while (1) {
        // Print the current state of the game
        printf("Planets:\n");
        for (int i = 0; i < MAX_PLANETS; i++) {
            if (planets[i].name[0]!= '\0') {
                printf("- %s (Size: %d, Population: %d)\n", planets[i].name, planets[i].size, planets[i].population);
            }
        }

        printf("\nAliens:\n");
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].name[0]!= '\0') {
                printf("- %s (Strength: %d, Intelligence: %d)\n", aliens[i].name, aliens[i].strength, aliens[i].intelligence);
            }
        }

        printf("\nItems:\n");
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].name[0]!= '\0') {
                printf("- %s (Value: %d)\n", items[i].name, items[i].value);
            }
        }

        // Ask the player for input
        char command[20];
        printf("\n> ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "explore") == 0) {
            // TODO: Implement explore command
        } else if (strcmp(command, "trade") == 0) {
            // TODO: Implement trade command
        } else if (strcmp(command, "fight") == 0) {
            // TODO: Implement fight command
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}