//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
} Item;

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

void createRoom(Room *room, const char *name, const char *description) {
    strcpy(room->name, name);
    strcpy(room->description, description);
    room->itemCount = 0;
}

void addItemToRoom(Room *room, const char *itemName, const char *itemDescription) {
    if (room->itemCount < MAX_ITEMS) {
        strcpy(room->items[room->itemCount].name, itemName);
        strcpy(room->items[room->itemCount].description, itemDescription);
        room->itemCount++;
    } else {
        printf("The room is full! Cannot add more items.\n");
    }
}

void displayRoom(Room *room) {
    printf("You are in %s.\n", room->name);
    printf("%s\n", room->description);
    if (room->itemCount > 0) {
        printf("You see:\n");
        for (int i = 0; i < room->itemCount; i++) {
            printf("- %s: %s\n", room->items[i].name, room->items[i].description);
        }
    }
}

void playGame() {
    Room livingRoom;
    createRoom(&livingRoom, "Living Room", "A cozy living room with a fireplace and a soft couch.");
    addItemToRoom(&livingRoom, "Key", "A small rusty key that looks like it belongs to an old door.");
    addItemToRoom(&livingRoom, "Book", "An ancient book filled with magical spells.");
    
    Room kitchen;
    createRoom(&kitchen, "Kitchen", "A bright kitchen filled with the aroma of fresh herbs.");
    addItemToRoom(&kitchen, "Knife", "A sharp chef's knife used for chopping ingredients.");
    addItemToRoom(&kitchen, "Cookbook", "A cookbook filled with delicious recipes.");

    Room *currentRoom = &livingRoom;
    char command[MAX_LENGTH];
    
    printf("Welcome to the Mystical Adventure Game!\n");
    printf("Type 'examine' to look around, 'go [room]' to move rooms, 'take [item]' to pick up items, and 'quit' to exit.\n");

    while (1) {
        displayRoom(currentRoom);
        printf("\n> ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(command, "examine") == 0) {
            printf("You examine the room.\n");
        } else if (strncmp(command, "go ", 3) == 0) {
            if (strcmp(command + 3, "kitchen") == 0) {
                currentRoom = &kitchen;
            } else if (strcmp(command + 3, "living room") == 0) {
                currentRoom = &livingRoom;
            } else {
                printf("You can't go there.\n");
            }
        } else if (strncmp(command, "take ", 5) == 0) {
            char itemName[MAX_LENGTH];
            strcpy(itemName, command + 5);
            int found = 0;
            for (int i = 0; i < currentRoom->itemCount; i++) {
                if (strcmp(currentRoom->items[i].name, itemName) == 0) {
                    found = 1;
                    printf("You take the %s.\n", currentRoom->items[i].name);
                    for (int j = i; j < currentRoom->itemCount - 1; j++) {
                        currentRoom->items[j] = currentRoom->items[j + 1];
                    }
                    currentRoom->itemCount--;
                    break;
                }
            }
            if (!found) {
                printf("There is no such item here.\n");
            }
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}