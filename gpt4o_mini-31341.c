//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[30];
    int collectible;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

void initializeGame(Location* locations);
void printLocation(Location* location);
void collectItem(Location* location, char* itemName);
void displayInventory(Item* inventory, int inventoryCount);
int checkItemInLocation(Location* location, char* itemName);

int main() {
    srand(time(NULL));
    Location locations[3];
    Item inventory[MAX_ITEMS];
    int inventoryCount = 0;
    int currentLocationIndex = 0;
    char command[MAX_COMMAND_LENGTH];
    
    initializeGame(locations);
    
    printf("Welcome to the Mysterious Forest!\n");
    
    while (1) {
        printLocation(&locations[currentLocationIndex]);
        
        printf("\nEnter a command (collect [item], inventory, move [location], or exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Removing trailing newline
        
        if (strncmp(command, "collect", 7) == 0) {
            char itemName[30];
            sscanf(command + 8, "%s", itemName);
            collectItem(&locations[currentLocationIndex], itemName);
            inventoryCount += checkItemInLocation(&locations[currentLocationIndex], itemName);
        } else if (strcmp(command, "inventory") == 0) {
            displayInventory(inventory, inventoryCount);
        } else if (strncmp(command, "move", 4) == 0) {
            if (strcmp(command + 5, "cave") == 0) {
                currentLocationIndex = 1;
            } else if (strcmp(command + 5, "clearing") == 0) {
                currentLocationIndex = 2;
            } else {
                printf("Invalid location! You can move to 'cave' or 'clearing'.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }
    
    return 0;
}

void initializeGame(Location* locations) {
    strcpy(locations[0].description, "You are at the edge of a dark forest. There are some shiny stones scattered around.");
    locations[0].itemCount = 2;
    strcpy(locations[0].items[0].name, "stone");
    locations[0].items[0].collectible = 1;
    strcpy(locations[0].items[1].name, "wood");
    locations[0].items[1].collectible = 1;

    strcpy(locations[1].description, "You are inside a damp cave. There are piles of mushrooms here.");
    locations[1].itemCount = 2;
    strcpy(locations[1].items[0].name, "mushroom");
    locations[1].items[0].collectible = 1;
    strcpy(locations[1].items[1].name, "glowstone");
    locations[1].items[1].collectible = 1;

    strcpy(locations[2].description, "You are in a sunlit clearing with beautiful flowers.");
    locations[2].itemCount = 1;
    strcpy(locations[2].items[0].name, "flower");
    locations[2].items[0].collectible = 1;
}

void printLocation(Location* location) {
    printf("%s\n", location->description);
    if (location->itemCount > 0) {
        printf("Items available to collect:\n");
        for (int i = 0; i < location->itemCount; i++) {
            if (location->items[i].collectible) {
                printf(" - %s\n", location->items[i].name);
            }
        }
    }
}

void collectItem(Location* location, char* itemName) {
    for (int i = 0; i < location->itemCount; i++) {
        if (strcmp(location->items[i].name, itemName) == 0 && location->items[i].collectible) {
            printf("You collected a %s!\n", itemName);
            location->items[i].collectible = 0; // Mark as collected
            return;
        }
    }
    printf("Item not found or already collected!\n");
}

void displayInventory(Item* inventory, int inventoryCount) {
    if (inventoryCount == 0) {
        printf("Your inventory is empty.\n");
        return;
    }
    
    printf("You have the following items in your inventory:\n");
    for (int i = 0; i < inventoryCount; i++) {
        printf(" - %s\n", inventory[i].name);
    }
}

int checkItemInLocation(Location* location, char* itemName) {
    for (int i = 0; i < location->itemCount; i++) {
        if (strcmp(location->items[i].name, itemName) == 0 && location->items[i].collectible == 0) {
            return 1; // Item was collected
        }
    }
    return 0; // Item not found
}