//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int isCollected;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[256];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Room* currentRoom;
} Player;

Room rooms[MAX_ROOMS];
Player player;

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "The Study");
    strcpy(rooms[0].description, "A dimly lit room filled with books and tobacco smoke.");
    strcpy(rooms[0].items[0].name, "Old Book");
    rooms[0].items[0].isCollected = 0;
    rooms[0].itemCount = 1;

    // Room 2
    strcpy(rooms[1].name, "The Kitchen");
    strcpy(rooms[1].description, "A cozy kitchen with the smell of freshly baked bread.");
    strcpy(rooms[1].items[0].name, "Recipe");
    rooms[1].items[0].isCollected = 0;
    rooms[1].itemCount = 1;

    // Room 3
    strcpy(rooms[2].name, "The Library");
    strcpy(rooms[2].description, "Walls full of books, a perfect place for a mystery.");
    strcpy(rooms[2].items[0].name, "Candle");
    rooms[2].items[0].isCollected = 0;
    rooms[2].itemCount = 1;

    // Room 4
    strcpy(rooms[3].name, "The Parlor");
    strcpy(rooms[3].description, "A comfortable sitting area with extravagant decorations.");
    strcpy(rooms[3].items[0].name, "Magnifying Glass");
    rooms[3].items[0].isCollected = 0;
    rooms[3].itemCount = 1;

    // Room 5
    strcpy(rooms[4].name, "The Garden");
    strcpy(rooms[4].description, "A beautiful garden, perfect for reflection.");
    strcpy(rooms[4].items[0].name, "Note");
    rooms[4].items[0].isCollected = 0;
    rooms[4].itemCount = 1;
}

void showCurrentRoom() {
    printf("\nYou are in: %s\n%s\n", player.currentRoom->name, player.currentRoom->description);
    printf("Items in this room:\n");
    for (int i = 0; i < player.currentRoom->itemCount; i++) {
        if (!player.currentRoom->items[i].isCollected) {
            printf("- %s\n", player.currentRoom->items[i].name);
        }
    }
}

void collectItem(char* itemName) {
    for (int i = 0; i < player.currentRoom->itemCount; i++) {
        if (strcmp(player.currentRoom->items[i].name, itemName) == 0 && !player.currentRoom->items[i].isCollected) {
            player.currentRoom->items[i].isCollected = 1;
            printf("You collected: %s\n", player.currentRoom->items[i].name);
            return;
        }
    }
    printf("Item not found or already collected.\n");
}

void moveToRoom(int roomIndex) {
    if (roomIndex >= 0 && roomIndex < MAX_ROOMS) {
        player.currentRoom = &rooms[roomIndex];
        printf("You move to %s.\n", player.currentRoom->name);
        showCurrentRoom();
    } else {
        printf("Invalid room number!\n");
    }
}

void displayInstructions() {
    printf("\nInstructions:\n");
    printf("1. Type 'collect <item name>' to collect an item.\n");
    printf("2. Type 'move <room number>' to move to a different room.\n");
    printf("3. Type 'quit' to exit the game.\n");
}

int main() {
    char command[50];
    int roomIndex;

    // Initialize the game
    initializeRooms();
    strcpy(player.name, "Sherlock Holmes");
    player.currentRoom = &rooms[0];  // Start in The Study

    // Game loop
    displayInstructions();
    showCurrentRoom();

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "collect ", 8) == 0) {
            collectItem(command + 8);  // Collect the item name
        } else if (strncmp(command, "move ", 5) == 0) {
            sscanf(command + 5, "%d", &roomIndex);
            moveToRoom(roomIndex);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}