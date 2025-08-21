//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 20
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int value;
} Item;

typedef struct {
    char description[256];
    Item *items[MAX_ITEMS];
    int itemCount;
} Room;

void initializeRoom(Room *room, const char *description) {
    strncpy(room->description, description, sizeof(room->description));
    room->itemCount = 0;
}

void addItemToRoom(Room *room, const char *itemName, int itemValue) {
    if (room->itemCount < MAX_ITEMS) {
        Item *item = (Item *)malloc(sizeof(Item));
        strncpy(item->name, itemName, sizeof(item->name));
        item->value = itemValue;
        room->items[room->itemCount++] = item;
    } else {
        printf("Room is full, can't add more items.\n");
    }
}

void freeRoomItems(Room *room) {
    for (int i = 0; i < room->itemCount; i++) {
        free(room->items[i]);
    }
}

void printRoom(Room *room) {
    printf("%s\n", room->description);
    if (room->itemCount > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->itemCount; i++) {
            printf("- %s (Value: %d)\n", room->items[i]->name, room->items[i]->value);
        }
    } else {
        printf("The room is empty.\n");
    }
}

void printInstructions() {
    printf("Commands:\n");
    printf("  go <direction> - Move in a specified direction (north, south, east, west)\n");
    printf("  take <item> - Take an item from the room\n");
    printf("  look - Look around the room\n");
    printf("  quit - Exit the game\n");
}

int main() {
    srand(time(NULL));
    
    Room rooms[4];
    initializeRoom(&rooms[0], "You are in a dark cave. There is a faint light to the north.");
    initializeRoom(&rooms[1], "You are in a brightly lit chamber filled with glittering treasures.");
    initializeRoom(&rooms[2], "You are in a damp hallway. The air is thick and the ground is slippery.");
    initializeRoom(&rooms[3], "You are in a small alcove. There seems to be something shiny nearby.");
    
    addItemToRoom(&rooms[1], "Gold Coin", 10);
    addItemToRoom(&rooms[1], "Diamond", 50);
    addItemToRoom(&rooms[3], "Emerald", 30);
    
    int currentRoom = 0;
    char input[256];
    
    printf("Welcome to the Cave Adventure!\n");
    printInstructions();
    
    while (1) {
        printRoom(&rooms[currentRoom]);
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strncmp(input, "quit", 4) == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strncmp(input, "look", 4) == 0) {
            continue; // Simply re-display the room
        } else if (strncmp(input, "go north", 8) == 0 && currentRoom == 0) {
            currentRoom = 1; // Move north
        } else if (strncmp(input, "go south", 8) == 0 && currentRoom == 1) {
            currentRoom = 0; // Move south
        } else if (strncmp(input, "go east", 7) == 0 && currentRoom == 2) {
            currentRoom = 3; // Move east
        } else if (strncmp(input, "go west", 7) == 0 && currentRoom == 3) {
            currentRoom = 2; // Move west
        } else if (strncmp(input, "take", 4) == 0) {
            char *itemName = input + 5;
            for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
                if (strcmp(rooms[currentRoom].items[i]->name, itemName) == 0) {
                    printf("You take the %s.\n", rooms[currentRoom].items[i]->name);
                    free(rooms[currentRoom].items[i]);
                    rooms[currentRoom].items[i] = rooms[currentRoom].items[--rooms[currentRoom].itemCount];
                    break;
                }
            }
        } else {
            printf("Command not recognized. Try again.\n");
        }
    }
    
    for (int i = 0; i < 4; i++) {
        freeRoomItems(&rooms[i]);
    }
    
    return 0;
}