//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int collected;
} Item;

typedef struct {
    char description[256];
    int hasDragon;
    Item items[MAX_ITEMS];
} Location;

void initializeGame(Location *locations, Item *playerItems, int *itemCount);
void displayLocation(Location *location);
void displayInventory(Item *playerItems, int itemCount);
int takeItem(Location *location, Item *playerItems, int *itemCount);
void moveToLocation(Location *locations, int *currentLocationIndex);
void battleDragon(void);
int gameOver(int win);
void gameInstructions(void);

int main() {
    Location locations[3];
    Item playerItems[MAX_ITEMS];
    int itemCount = 0;
    int currentLocationIndex = 0;

    initializeGame(locations, playerItems, &itemCount);
    gameInstructions();

    while (1) {
        displayLocation(&locations[currentLocationIndex]);
        printf("What do you want to do? (take, move, inventory, exit): ");
        
        char action[10];
        scanf("%s", action);

        if (strcmp(action, "take") == 0) {
            if (takeItem(&locations[currentLocationIndex], playerItems, &itemCount)) {
                printf("You have taken an item!\n");
            } else {
                printf("No items to take.\n");
            }
        } else if (strcmp(action, "move") == 0) {
            moveToLocation(locations, &currentLocationIndex);
        } else if (strcmp(action, "inventory") == 0) {
            displayInventory(playerItems, itemCount);
        } else if (strcmp(action, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid action!\n");
        }

        if (locations[currentLocationIndex].hasDragon) {
            battleDragon();
            if (gameOver(1)) break;
        }
    }

    return 0;
}

void initializeGame(Location *locations, Item *playerItems, int *itemCount) {
    strncpy(locations[0].description, "You are in a dark forest. You see a cave to the north.", 256);
    locations[0].hasDragon = 0;
    strncpy(locations[0].items[0].name, "Mysterious Key", MAX_NAME_LENGTH);
    locations[0].items[0].collected = 0;

    strncpy(locations[1].description, "You enter the cave. A fearsome dragon guards the way!", 256);
    locations[1].hasDragon = 1;
    strncpy(locations[1].items[0].name, "Dragon Scale", MAX_NAME_LENGTH);
    locations[1].items[0].collected = 0;

    strncpy(locations[2].description, "You are in the castle. The princess is locked in a tower!", 256);
    locations[2].hasDragon = 0;
    strncpy(locations[2].items[0].name, "Golden Crown", MAX_NAME_LENGTH);
    locations[2].items[0].collected = 0;

    *itemCount = 0;
}

void displayLocation(Location *location) {
    printf("\nLocation: %s\n", location->description);
}

void displayInventory(Item *playerItems, int itemCount) {
    printf("\nYour inventory:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("- %s\n", playerItems[i].name);
    }
    if (itemCount == 0) {
        printf("Your inventory is empty.\n");
    }
}

int takeItem(Location *location, Item *playerItems, int *itemCount) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (!location->items[i].collected) {
            playerItems[*itemCount] = location->items[i];
            playerItems[*itemCount].collected = 1;
            location->items[i].collected = 1;
            (*itemCount)++;
            return 1; // Item was successfully taken
        }
    }
    return 0; // No item was taken
}

void moveToLocation(Location *locations, int *currentLocationIndex) {
    int newLocationIndex;
    printf("Select new location: (0: Forest, 1: Cave, 2: Castle): ");
    scanf("%d", &newLocationIndex);
    if (newLocationIndex >= 0 && newLocationIndex < 3) {
        *currentLocationIndex = newLocationIndex;
    } else {
        printf("Invalid location choice.\n");
    }
}

void battleDragon(void) {
    printf("\nYou confront the dragon!\n");
    printf("Choose your attack (1: Use Key, 2: Use Scale): ");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
        printf("The key magically weakens the dragon! You defeated it!\n");
    } else {
        printf("The scale grants you protection. You bravely fought and defeated the dragon!\n");
    }
}

int gameOver(int win) {
    if (win) {
        printf("Congratulations! You've completed the quest!\n");
    } else {
        printf("You were defeated. Game over!\n");
    }
    return 1; // Indicates exit
}

void gameInstructions(void) {
    printf("Welcome to the Adventure Game!\n");
    printf("Your goal is to defeat the dragon and rescue the princess.\n");
    printf("You can take items, move to different locations, check your inventory, or exit the game.\n");
    printf("Have fun!\n");
}