//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define ROOM_COUNT 5
#define BUFFER_SIZE 100

typedef struct {
    char name[30];
    char description[100];
    int hasItem;
} Room;

typedef struct {
    char name[30];
    char description[100];
} Item;

Room house[ROOM_COUNT];
Item inventory[MAX_ITEMS];
int inventoryCount = 0;
int currentRoom = 0;

void initializeRooms() {
    strcpy(house[0].name, "Entrance Hall");
    strcpy(house[0].description, "You are in a dimly lit entrance hall. There are doors to the east and west.");
    house[0].hasItem = 1; // There is an item here

    strcpy(house[1].name, "Library");
    strcpy(house[1].description, "You are surrounded by dusty bookshelves. There is a door to the south.");
    house[1].hasItem = 0; // No item here

    strcpy(house[2].name, "Dining Room");
    strcpy(house[2].description, "A grand dining table is set up. There is an eerie silence around the room.");
    house[2].hasItem = 1; // There is an item here

    strcpy(house[3].name, "Cellar");
    strcpy(house[3].description, "You can hear dripping water. It's quite dark here. There is a door to the north.");
    house[3].hasItem = 1; // There is an item here

    strcpy(house[4].name, "Attic");
    strcpy(house[4].description, "You find yourself in a dusty attic filled with old furniture. It's creepy in here.");
    house[4].hasItem = 0; // No item here
}

void displayCurrentRoom() {
    printf("You are in the %s.\n", house[currentRoom].name);
    printf("%s\n", house[currentRoom].description);
}

void addItemToInventory(char *itemName, char *itemDescription) {
    if (inventoryCount < MAX_ITEMS) {
        strcpy(inventory[inventoryCount].name, itemName);
        strcpy(inventory[inventoryCount].description, itemDescription);
        inventoryCount++;
        printf("You picked up: %s\n", itemName);
    } else {
        printf("Your inventory is full!\n");
    }
}

void lookAround() {
    if (house[currentRoom].hasItem) {
        addItemToInventory("Mysterious Key", "A rusty old key with a strange engraving.");
        house[currentRoom].hasItem = 0; // The item is now taken
    } else {
        printf("There's nothing else to find here.\n");
    }
}

void goToRoom(char *direction) {
    if (strcmp(direction, "east") == 0 && currentRoom == 0) {
        currentRoom = 1; // Move to the library
    } else if (strcmp(direction, "west") == 0 && currentRoom == 0) {
        currentRoom = 2; // Move to the dining room
    } else if (strcmp(direction, "south") == 0 && currentRoom == 1) {
        currentRoom = 3; // Move to the cellar
    } else if (strcmp(direction, "north") == 0 && currentRoom == 3) {
        currentRoom = 1; // Return to the library
    } else if (strcmp(direction, "east") == 0 && currentRoom == 3) {
        currentRoom = 4; // Move to the attic
    } else if (strcmp(direction, "west") == 0 && currentRoom == 4) {
        currentRoom = 3; // Return to the cellar
    } else {
        printf("You can't go that way!\n");
    }
}

void printInventory() {
    printf("Your inventory:\n");
    for (int i = 0; i < inventoryCount; i++) {
        printf(" - %s: %s\n", inventory[i].name, inventory[i].description);
    }
}

int main() {
    char command[BUFFER_SIZE];

    // Initialize the rooms and inventory
    initializeRooms();
    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        displayCurrentRoom();
        printf("What do you want to do? (look, go [direction], inventory, quit): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "look") == 0) {
            lookAround();
        } else if (strncmp(command, "go ", 3) == 0) {
            goToRoom(command + 3);
        } else if (strcmp(command, "inventory") == 0) {
            printInventory();
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}