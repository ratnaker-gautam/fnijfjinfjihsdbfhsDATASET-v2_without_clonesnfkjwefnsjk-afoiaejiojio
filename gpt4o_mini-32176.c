//GPT-4o-mini DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESCRIPTION 256
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    char description[MAX_DESCRIPTION];
} Item;

typedef struct {
    char name[30];
    char description[MAX_DESCRIPTION];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

Location garden;
Location pond;
Location bench;

Location* currentLocation;

void initializeLocations() {
    // Initialize Garden
    strcpy(garden.name, "Garden");
    strcpy(garden.description, "You are in a beautiful garden filled with colorful flowers and hummingbirds.");
    strcpy(garden.items[0].name, "Rose");
    strcpy(garden.items[0].description, "A fragrant red rose blooms beautifully.");
    strcpy(garden.items[1].name, "Sunflower");
    strcpy(garden.items[1].description, "A tall sunflower smiles at the sun.");
    garden.itemCount = 2;

    // Initialize Pond
    strcpy(pond.name, "Pond");
    strcpy(pond.description, "A serene pond, where frogs croak and lilies float gently.");
    strcpy(pond.items[0].name, "Water Lily");
    strcpy(pond.items[0].description, "A stunning white water lily.");
    pond.itemCount = 1;

    // Initialize Bench
    strcpy(bench.name, "Bench");
    strcpy(bench.description, "A wooden bench beneath a willow tree, perfect for resting.");
    strcpy(bench.items[0].name, "Notebook");
    strcpy(bench.items[0].description, "A blank notebook for jotting down your thoughts.");
    bench.itemCount = 1;

    // Start in the garden
    currentLocation = &garden;
}

void displayLocation() {
    printf("\nYou are at the %s.\n", currentLocation->name);
    printf("%s\n", currentLocation->description);
    if (currentLocation->itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < currentLocation->itemCount; i++) {
            printf(" - %s\n", currentLocation->items[i].name);
        }
    }
}

void useItem(char *itemName) {
    for (int i = 0; i < currentLocation->itemCount; i++) {
        if (strcmp(currentLocation->items[i].name, itemName) == 0) {
            printf("You pick up the %s. %s\n", currentLocation->items[i].name, currentLocation->items[i].description);
            return;
        }
    }
    printf("There's no such item here.\n");
}

void moveTo(char *locationName) {
    if (strcmp(locationName, "garden") == 0) {
        currentLocation = &garden;
    } else if (strcmp(locationName, "pond") == 0) {
        currentLocation = &pond;
    } else if (strcmp(locationName, "bench") == 0) {
        currentLocation = &bench;
    } else {
        printf("You cannot move to that location.\n");
        return;
    }
    displayLocation();
}

void printInstructions() {
    printf("Instructions:\n");
    printf("Type 'look' to view your surroundings.\n");
    printf("Type 'move [location]' to walk to another location (garden, pond, bench).\n");
    printf("Type 'use [item]' to pick up an item.\n");
    printf("Type 'exit' to leave the garden.\n");
}

int main() {
    char command[50];

    initializeLocations();
    printInstructions();
    displayLocation();

    while (1) {
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        if (strcmp(command, "exit") == 0) {
            printf("Thank you for visiting the peaceful garden! Goodbye.\n");
            break;
        } else if (strcmp(command, "look") == 0) {
            displayLocation();
        } else if (strncmp(command, "move ", 5) == 0) {
            moveTo(command + 5);
        } else if (strncmp(command, "use ", 4) == 0) {
            useItem(command + 4);
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    
    return 0;
}