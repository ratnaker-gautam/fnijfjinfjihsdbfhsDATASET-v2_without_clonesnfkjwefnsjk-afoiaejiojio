//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 50
#define INVENTORY_SIZE 3

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[256];
} Room;

typedef struct {
    char items[INVENTORY_SIZE][20];
    int count;
} Inventory;

Room rooms[MAX_ROOMS];
Inventory playerInventory;

void initializeRooms() {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You stand in a dark, cold hall, with whispers echoing around you.");
    
    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "Dusty bookshelves tower around you; the air is thick with mystery.");
    
    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "An eerie dining table is set for dinner, but there are no guests.");
    
    strcpy(rooms[3].name, "Basement");
    strcpy(rooms[3].description, "A damp and dark basement, filled with strange sounds and shadows.");
    
    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "The attic is cluttered with old furniture and memories long forgotten.");
}

void displayRoom(int roomIndex) {
    printf("You are in the %s.\n", rooms[roomIndex].name);
    printf("%s\n", rooms[roomIndex].description);
}

void addItemToInventory(char *item) {
    if (playerInventory.count < INVENTORY_SIZE) {
        strcpy(playerInventory.items[playerInventory.count], item);
        playerInventory.count++;
        printf("You have picked up a %s.\n", item);
    } else {
        printf("Your inventory is full!\n");
    }
}

int randomEvent() {
    return rand() % 5; // Random event from 0 to 4
}

void encounterEvent() {
    int event = randomEvent();
    switch (event) {
        case 0:
            printf("A ghost appears! You freeze in fear but manage to escape!\n");
            break;
        case 1:
            printf("You hear a loud crash! Something just fell over in the next room...\n");
            break;
        case 2:
            addItemToInventory("Candle");
            break;
        case 3:
            printf("You hear faint whispers. Do you follow them? (yes/no)\n");
            break;
        case 4:
            printf("You find a mysterious key on the floor...\n");
            addItemToInventory("Mysterious Key");
            break;
    }
}

void explore() {
    int currentRoom = 0;
    char command[10];
    
    while (1) {
        displayRoom(currentRoom);
        encounterEvent();

        printf("What would you like to do? (explore/quit)\n");
        scanf("%s", command);
        
        if (strcmp(command, "quit") == 0) {
            printf("You decided to leave the haunted house. Safe travels!\n");
            break;
        } else if (strcmp(command, "explore") == 0) {
            currentRoom = (currentRoom + 1) % MAX_ROOMS; // Move to the next room
        } else {
            printf("Unknown command. Try again!\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    playerInventory.count = 0; // Start with an empty inventory

    printf("Welcome to the Haunted House Simulator!\n");
    initializeRooms();
    explore();

    printf("Your inventory contains:\n");
    for (int i = 0; i < playerInventory.count; i++) {
        printf("- %s\n", playerInventory.items[i]);
    }

    printf("Thanks for playing!\n");
    return 0;
}