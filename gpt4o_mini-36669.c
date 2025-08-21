//GPT-4o-mini DATASET v1.0 Category: Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_LOCATION_NAME 30
#define MAX_OBJECT_NAME 20

typedef struct {
    char name[MAX_OBJECT_NAME];
    int isFound;
} Object;

typedef struct {
    char name[MAX_LOCATION_NAME];
    char description[256];
    Object objects[5];
    int numObjects;
} Location;

typedef struct {
    char name[MAX_OBJECT_NAME];
    int inventorySize;
    Object inventory[5];
} Player;

void initializeGame(Player *player, Location locations[], int *numLocations);
void displayLocation(Location location);
void displayInventory(Player player);
void handleInput(Player *player, Location locations[], int numLocations);

int main() {
    Player player;
    Location locations[5];
    int numLocations = 0;

    initializeGame(&player, locations, &numLocations);
    while (1) {
        displayLocation(locations[player.inventorySize]);
        handleInput(&player, locations, numLocations);
    }

    return 0;
}

void initializeGame(Player *player, Location locations[], int *numLocations) {
    strcpy(player->name, "Adventurer");
    player->inventorySize = 0;

    // Initialize locations
    strcpy(locations[0].name, "Enchanted Forest");
    strcpy(locations[0].description, "A mystical forest filled with towering trees and magical creatures.");
    strcpy(locations[0].objects[0].name, "Magic Wand");
    locations[0].objects[0].isFound = 0;
    locations[0].numObjects = 1;

    strcpy(locations[1].name, "Abandoned Castle");
    strcpy(locations[1].description, "An old castle that seems to have been forgotten by time.");
    strcpy(locations[1].objects[0].name, "Ancient Shield");
    locations[1].objects[0].isFound = 0;
    locations[1].numObjects = 1;

    *numLocations = 2; // Number of locations available
}

void displayLocation(Location location) {
    printf("\nYou are in: %s\n", location.name);
    printf("%s\n", location.description);
    for (int i = 0; i < location.numObjects; i++) {
        if (!location.objects[i].isFound) {
            printf("You see a %s here.\n", location.objects[i].name);
        }
    }
}

void displayInventory(Player player) {
    printf("\nInventory:\n");
    for (int i = 0; i < player.inventorySize; i++) {
        printf("- %s\n", player.inventory[i].name);
    }
    if (player.inventorySize == 0) {
        printf("Your inventory is empty.\n");
    }
}

void handleInput(Player *player, Location locations[], int numLocations) {
    char input[MAX_INPUT_LENGTH];
    printf("What would you like to do? (Look / Take [object] / Inventory / Quit): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; 

    if (strcmp(input, "Inventory") == 0) {
        displayInventory(*player);
    } else if (strncmp(input, "Take ", 5) == 0) {
        char *objectName = input + 5;
        for (int i = 0; i < locations[player->inventorySize].numObjects; i++) {
            if (strcmp(locations[player->inventorySize].objects[i].name, objectName) == 0) {
                if (!locations[player->inventorySize].objects[i].isFound) {
                    player->inventory[player->inventorySize] = locations[player->inventorySize].objects[i];
                    player->inventorySize++;
                    locations[player->inventorySize].objects[i].isFound = 1;
                    printf("You have taken the %s.\n", objectName);
                } else {
                    printf("You have already taken the %s.\n", objectName);
                }
                return;
            }
        }
        printf("No such object found.\n");
    } else if (strcmp(input, "Quit") == 0) {
        printf("Thanks for playing!\n");
        exit(0);
    } else {
        printf("Invalid command.\n");
    }
}