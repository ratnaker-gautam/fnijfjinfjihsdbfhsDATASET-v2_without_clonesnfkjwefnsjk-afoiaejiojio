//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    char description[80];
    int north;
    int south;
    int east;
    int west;
} Room;

typedef struct {
    char name[20];
    char description[80];
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];

int currentRoom;
int inventory[MAX_ITEMS];

void printRoom(Room room) {
    printf("\n%s\n", room.name);
    printf("%s\n", room.description);
}

void printInventory() {
    printf("\nInventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i]) {
            printf(" - %s\n", items[i].name);
        }
    }
}

int main() {
    // Initialize rooms
    strcpy(rooms[0].name, "The foyer");
    strcpy(rooms[0].description, "You enter a grand foyer. A large staircase leads up to the second floor. There is a door to the north and east.");
    rooms[0].north = 1;
    rooms[0].east = 2;

    strcpy(rooms[1].name, "The library");
    strcpy(rooms[1].description, "You step into a large library. Bookshelves line the walls, filled with books of all shapes and sizes. A large desk sits in the center of the room.");
    rooms[1].south = 0;

    strcpy(rooms[2].name, "The dining room");
    strcpy(rooms[2].description, "You enter a grand dining room. A long table stretches the length of the room. A large fireplace crackles in the corner.");
    rooms[2].west = 0;

    // Initialize items
    strcpy(items[0].name, "Key");
    strcpy(items[0].description, "A small golden key.");

    strcpy(items[1].name, "Sword");
    strcpy(items[1].description, "A sharp steel sword.");

    // Initialize player
    currentRoom = 0;
    memset(inventory, 0, sizeof(inventory));

    // Game loop
    while (1) {
        // Print current room
        printRoom(rooms[currentRoom]);

        // Get player input
        char input[80];
        printf("\nWhat do you want to do?\n");
        scanf(" %s", input);

        // Parse player input
        if (!strcmp(input, "north") && rooms[currentRoom].north != 0) {
            currentRoom = rooms[currentRoom].north;
        } else if (!strcmp(input, "south") && rooms[currentRoom].south != 0) {
            currentRoom = rooms[currentRoom].south;
        } else if (!strcmp(input, "east") && rooms[currentRoom].east != 0) {
            currentRoom = rooms[currentRoom].east;
        } else if (!strcmp(input, "west") && rooms[currentRoom].west != 0) {
            currentRoom = rooms[currentRoom].west;
        } else if (!strcmp(input, "look")) {
            printRoom(rooms[currentRoom]);
        } else if (!strcmp(input, "inventory")) {
            printInventory();
        } else if (!strcmp(input, "quit")) {
            break;
        }
    }

    return 0;
}