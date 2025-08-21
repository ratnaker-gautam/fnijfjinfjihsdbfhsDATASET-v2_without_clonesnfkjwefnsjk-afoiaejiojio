//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_GHOSTS 3

typedef struct {
    char name[30];
    int scareFactor;
    int isActive;
} Ghost;

typedef struct {
    char name[30];
    int hidden;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
    Ghost ghosts[MAX_GHOSTS];
    int ghostCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].description, "You are in a dark, dusty attic. It feels cold here.");
    strcpy(rooms[0].items[0].name, "old_key");
    rooms[0].items[0].hidden = 0;
    rooms[0].itemCount = 1;
    strcpy(rooms[0].ghosts[0].name, "Old Lady");
    rooms[0].ghosts[0].scareFactor = 5;
    rooms[0].ghosts[0].isActive = 1;
    rooms[0].ghostCount = 1;

    // Room 2
    strcpy(rooms[1].description, "You've entered a creepy kitchen. Sounds of rattling pots echo.");
    strcpy(rooms[1].items[0].name, "rusty_knife");
    rooms[1].items[0].hidden = 0;
    rooms[1].itemCount = 1;
    strcpy(rooms[1].ghosts[0].name, "Chef Ghost");
    rooms[1].ghosts[0].scareFactor = 6;
    rooms[1].ghosts[0].isActive = 1;
    rooms[1].ghostCount = 1;

    // Room 3
    strcpy(rooms[2].description, "This is the living room, filled with old furniture and strange portraits.");
    strcpy(rooms[2].items[0].name, "haunted_portrait");
    rooms[2].items[0].hidden = 0;
    rooms[2].itemCount = 1;
    strcpy(rooms[2].ghosts[0].name, "Man in Portrait");
    rooms[2].ghosts[0].scareFactor = 7;
    rooms[2].ghosts[0].isActive = 1;
    rooms[2].ghostCount = 1;

    // Add more rooms as needed...
}

void displayRoom() {
    printf("Current Room: %s\n", rooms[currentRoom].description);
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (!rooms[currentRoom].items[i].hidden) {
            printf("You see a %s.\n", rooms[currentRoom].items[i].name);
        }
    }
    for (int i = 0; i < rooms[currentRoom].ghostCount; i++) {
        if (rooms[currentRoom].ghosts[i].isActive) {
            printf("Beware of the %s! (Scare Factor: %d)\n", rooms[currentRoom].ghosts[i].name, rooms[currentRoom].ghosts[i].scareFactor);
        }
    }
}

void moveRoom(int newRoom) {
    if (newRoom < 0 || newRoom >= MAX_ROOMS) {
        printf("You cannot move there!\n");
        return;
    }
    currentRoom = newRoom;
    printf("You move to the new room.\n");
}

void findItem(char *itemName) {
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (strcmp(itemName, rooms[currentRoom].items[i].name) == 0 && !rooms[currentRoom].items[i].hidden) {
            printf("You found a %s!\n", itemName);
            rooms[currentRoom].items[i].hidden = 1; // Mark item as found
            return;
        }
    }
    printf("No such item found here!\n");
}

void scare() {
    for (int i = 0; i < rooms[currentRoom].ghostCount; i++) {
        if (rooms[currentRoom].ghosts[i].isActive) {
            printf("You got scared by the %s! (Scare Factor: %d)\n", rooms[currentRoom].ghosts[i].name, rooms[currentRoom].ghosts[i].scareFactor);
        }
    }
}

void gameLoop() {
    char command[30];
    while (1) {
        displayRoom();
        printf("Enter a command (move, find, scare, exit): ");
        scanf("%s", command);
        if (strcmp(command, "move") == 0) {
            int newRoom;
            printf("Enter room number (0-9): ");
            scanf("%d", &newRoom);
            moveRoom(newRoom);
        } else if (strcmp(command, "find") == 0) {
            char itemName[30];
            printf("Enter item name to find: ");
            scanf("%s", itemName);
            findItem(itemName);
        } else if (strcmp(command, "scare") == 0) {
            scare();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting haunted house simulator...\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initializeRooms();
    printf("Welcome to the Haunted House Simulator!\n");
    gameLoop();
    return 0;
}