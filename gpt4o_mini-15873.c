//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMMAND_LENGTH 30
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

void initLocations(Location locations[]) {
    strcpy(locations[0].description, "You are at the edge of a dark forest. You hear strange noises.");
    locations[0].itemCount = 0;

    strcpy(locations[1].description, "You are deeper in the forest. There are ancient trees all around.");
    locations[1].itemCount = 0;

    strcpy(locations[2].description, "You find a clearing with a magical fountain. It is rumored to grant wishes.");
    locations[2].itemCount = 0;

    strcpy(locations[3].description, "You have reached a cavern. There is a strong wind howling inside.");
    locations[3].itemCount = 0;

    strcpy(locations[4].description, "You stand before a towering castle that seems abandoned.");
    locations[4].itemCount = 0;
}

void addItem(Location *location, char *itemName) {
    if (location->itemCount < MAX_ITEMS) {
        strcpy(location->items[location->itemCount].name, itemName);
        location->items[location->itemCount].collected = 0; // Not collected yet
        location->itemCount++;
        printf("You found a %s!\n", itemName);
    } else {
        printf("You can't carry any more items.\n");
    }
}

void displayItems(Location *location) {
    if (location->itemCount == 0) {
        printf("There are no items here.\n");
        return;
    }

    printf("Items available:\n");
    for (int i = 0; i < location->itemCount; i++) {
        printf(" - %s\n", location->items[i].name);
    }
}

void visitLocation(Location locations[], int *currentLocation) {
    printf("%s\n", locations[*currentLocation].description);
    displayItems(&locations[*currentLocation]);
}

void moveToLocation(int *currentLocation, char direction) {
    switch (direction) {
        case 'n': 
            if (*currentLocation < 4) (*currentLocation)++;
            else printf("You can't move further north.\n");
            break;
        case 's': 
            if (*currentLocation > 0) (*currentLocation)--;
            else printf("You can't move further south.\n");
            break;
        default: 
            printf("Invalid direction. Use 'n' for north or 's' for south.\n");
            break;
    }
}

void collectItem(Location *location, char *itemName) {
    for (int i = 0; i < location->itemCount; i++) {
        if (strcmp(location->items[i].name, itemName) == 0) {
            if (!location->items[i].collected) {
                location->items[i].collected = 1; // Mark as collected
                printf("You collected the %s!\n", itemName);
                return;
            } else {
                printf("You've already collected the %s.\n", itemName);
                return;
            }
        }
    }
    printf("There is no %s here to collect.\n", itemName);
}

int main() {
    Location locations[5];
    int currentLocation = 0;
    char command[MAX_COMMAND_LENGTH];

    srand(time(0));
    initLocations(locations);

    // Adding items to different locations randomly
    addItem(&locations[0], "Mysterious Stone");
    addItem(&locations[1], "Ancient Map");
    addItem(&locations[2], "Magic Potion");
    addItem(&locations[3], "Shiny Gem");
    addItem(&locations[4], "Old Key");

    printf("Welcome to the Forest Adventure Game!\n");
    printf("Type 'help' to see the list of commands.\n");

    while (1) {
        visitLocation(locations, &currentLocation);
        printf("What would you like to do?\n");
        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands: \n");
            printf(" - n (move north)\n");
            printf(" - s (move south)\n");
            printf(" - collect <item> (collect an item)\n");
            printf(" - items (view collected items)\n");
            printf(" - quit (exit the game)\n");
        } else if (strncmp(command, "collect ", 8) == 0) {
            collectItem(&locations[currentLocation], command + 8);
        } else if (strcmp(command, "items") == 0) {
            displayItems(&locations[currentLocation]);
        } else {
            moveToLocation(&currentLocation, command[0]);
        }
    }

    return 0;
}