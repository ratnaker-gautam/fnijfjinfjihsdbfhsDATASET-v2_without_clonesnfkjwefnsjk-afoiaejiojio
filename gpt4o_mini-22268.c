//GPT-4o-mini DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    int isKey;
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
    int isLocked;
} Room;

Room rooms[MAX_ROOMS];
int currentRoomIndex = 0;
int keysCollected = 0;

void setupRooms() {
    // Room 1
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of the dungeon. There are doors to the north.");
    rooms[0].isLocked = 0;
    rooms[0].itemCount = 1;
    strcpy(rooms[0].items[0].name, "Old Key");
    rooms[0].items[0].isKey = 1;

    // Room 2
    strcpy(rooms[1].name, "Hallway");
    strcpy(rooms[1].description, "A narrow hallway with torches on the walls. There is a door to the south and one to the east.");
    rooms[1].isLocked = 1; // Locked room
    rooms[1].itemCount = 1;
    strcpy(rooms[1].items[0].name, "Rusty Sword");
    rooms[1].items[0].isKey = 0;

    // Room 3
    strcpy(rooms[2].name, "Treasure Room");
    strcpy(rooms[2].description, "A room glittering with gold coins and jewels. There is an exit to the west.");
    rooms[2].isLocked = 0;
    rooms[2].itemCount = 1;
    strcpy(rooms[2].items[0].name, "Treasure Map");
    rooms[2].items[0].isKey = 0;

    // Room 4
    strcpy(rooms[3].name, "Dungeon Cell");
    strcpy(rooms[3].description, "A dark, damp cell with chains hanging on the wall. There is a door to the north.");
    rooms[3].isLocked = 1; // Locked room
    rooms[3].itemCount = 0;

    // Room 5
    strcpy(rooms[4].name, "Secret Room");
    strcpy(rooms[4].description, "A hidden chamber filled with secrets! You found a key here.");
    rooms[4].isLocked = 0;
    rooms[4].itemCount = 1;
    strcpy(rooms[4].items[0].name, "Golden Key");
    rooms[4].items[0].isKey = 1;
}

void printCurrentRoom() {
    Room currentRoom = rooms[currentRoomIndex];
    printf("\nYou are in: %s\n", currentRoom.name);
    printf("%s\n", currentRoom.description);
    if (currentRoom.itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < currentRoom.itemCount; i++) {
            printf("- %s\n", currentRoom.items[i].name);
        }
    }
    if (currentRoom.isLocked) {
        printf("This room is locked. You need a key to enter.\n");
    }
}

void collectItem() {
    Room* currentRoom = &rooms[currentRoomIndex];
    if (currentRoom->itemCount > 0) {
        printf("You collected: %s\n", currentRoom->items[0].name);
        if (currentRoom->items[0].isKey) {
            keysCollected++;
            printf("You found a key! Total keys: %d\n", keysCollected);
        }
        currentRoom->itemCount--;
    } else {
        printf("There are no items left to collect in this room.\n");
    }
}

void changeRoom(char direction) {
    if (direction == 'n' && currentRoomIndex == 0) {
        currentRoomIndex = 1; // to Hallway
    } else if (direction == 's' && currentRoomIndex == 1) {
        currentRoomIndex = 0; // to Entrance
    } else if (direction == 'e' && currentRoomIndex == 1) {
        if (rooms[2].isLocked && keysCollected == 0) {
            printf("The door to the Treasure Room is locked!\n");
            return;
        }
        currentRoomIndex = 2; // to Treasure Room
    } else if (direction == 'w' && currentRoomIndex == 2) {
        currentRoomIndex = 1; // back to Hallway
    } else if (direction == 'n' && currentRoomIndex == 3) {
        if (rooms[3].isLocked && keysCollected > 0) {
            rooms[3].isLocked = 0; // Unlock Dungeon Cell
            printf("You used a key to unlock the Dungeon Cell.\n");
            return;
        }
        currentRoomIndex = 4; // to Secret Room
    } else if (direction == 's' && currentRoomIndex == 4) {
        currentRoomIndex = 3; // to Dungeon Cell
    } else {
        printf("You cannot go that way!\n");
    }
}

int main() {
    char command[30];

    srand(time(NULL));
    setupRooms();
    
    while (1) {
        printCurrentRoom();
        printf("Enter a command (collect, n, s, e, w, quit): ");
        scanf("%s", command);

        if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "n") == 0 || strcmp(command, "s") == 0 || 
                   strcmp(command, "e") == 0 || strcmp(command, "w") == 0) {
            changeRoom(command[0]);
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting game. Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
    
    return 0;
}