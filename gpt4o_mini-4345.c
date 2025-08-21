//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_GHOSTS 3

typedef struct {
    char name[20];
    int hasItem;
} Item;

typedef struct {
    char description[100];
    int roomNumber;
    Item items[MAX_ITEMS];
    int ghostPresent;
} Room;

Room house[MAX_ROOMS];
int currentRoom;
int collectedItems = 0;

void initializeHouse() {
    // Initialize rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(house[i].description, "You are in room %d. It looks spooky!", i + 1);
        house[i].roomNumber = i + 1;
        house[i].ghostPresent = rand() % 2;  // 50% chance of ghost presence

        // Initialize items
        for (int j = 0; j < MAX_ITEMS; j++) {
            sprintf(house[i].items[j].name, "Item %d", j + 1);
            house[i].items[j].hasItem = rand() % 2;  // 50% chance to have item
        }
    }
}

void displayCurrentRoom() {
    printf("%s\n", house[currentRoom].description);
    if (house[currentRoom].ghostPresent) {
        printf("A ghost is lurking in this room! Beware!\n");
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (house[currentRoom].items[i].hasItem) {
            printf("You see %s here.\n", house[currentRoom].items[i].name);
        }
    }
}

void moveToRoom(int roomNumber) {
    if (roomNumber >= 1 && roomNumber <= MAX_ROOMS) {
        currentRoom = roomNumber - 1;
        displayCurrentRoom();
    } else {
        printf("There is no such room.\n");
    }
}

void collectItem(int itemIndex) {
    if (house[currentRoom].items[itemIndex].hasItem) {
        printf("You have collected %s.\n", house[currentRoom].items[itemIndex].name);
        house[currentRoom].items[itemIndex].hasItem = 0; // Remove item from room
        collectedItems++;
    } else {
        printf("There is no such item here.\n");
    }
}

void encounterGhost() {
    if (house[currentRoom].ghostPresent) {
        printf("You were scared by a ghost! You lost an item.\n");
        if (collectedItems > 0) {
            collectedItems--;
        }
        house[currentRoom].ghostPresent = 0; // Ghost disappears
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    currentRoom = 0; // Start in room 1
    initializeHouse();
    
    char command[20];
    
    printf("Welcome to the Haunted House Simulator!\n");
    displayCurrentRoom();

    while (1) {
        printf("Enter a command (move <room number>, collect <item number>, exit): ");
        fgets(command, sizeof(command), stdin);
        char* token = strtok(command, " ");

        if (strcmp(token, "move") == 0) {
            token = strtok(NULL, " ");
            int roomNumber = atoi(token);
            moveToRoom(roomNumber);
            encounterGhost();
        } else if (strcmp(token, "collect") == 0) {
            token = strtok(NULL, " ");
            int itemNumber = atoi(token) - 1; // Convert to 0-based index
            collectItem(itemNumber);
        } else if (strcmp(token, "exit") == 0) {
            printf("You have collected %d items. Goodbye!\n", collectedItems);
            break;
        } else {
            printf("Invalid command. Try again!\n");
        }
    }
    
    return 0;
}