//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 5
#define MAX_DESC_LENGTH 100

typedef struct {
    char name[20];
    int isCollected;
} Item;

typedef struct {
    char name[20];
    char description[MAX_DESC_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "Hall");
    strcpy(rooms[0].description, "You are in a grand hall. There are doors to the north and east.");
    rooms[0].itemCount = 1;
    strcpy(rooms[0].items[0].name, "Key");
    rooms[0].items[0].isCollected = 0;

    // Room 2
    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "You are in a dusty library. There is a door to the south and a passage to the east.");
    rooms[1].itemCount = 1;
    strcpy(rooms[1].items[0].name, "Book");
    rooms[1].items[0].isCollected = 0;

    // Room 3
    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "You are in a dark kitchen. There is a door to the west.");
    rooms[2].itemCount = 1;
    strcpy(rooms[2].items[0].name, "Knife");
    rooms[2].items[0].isCollected = 0;

    // Room 4
    strcpy(rooms[3].name, "Garden");
    strcpy(rooms[3].description, "You are in a beautiful garden. There is a door to the west.");
    rooms[3].itemCount = 0;

    // Room 5
    strcpy(rooms[4].name, "Dungeon");
    strcpy(rooms[4].description, "You are in a dark dungeon. There seems to be an exit to the north.");
    rooms[4].itemCount = 0;
}

void collectItem(int roomIndex) {
    for (int i = 0; i < rooms[roomIndex].itemCount; i++) {
        if (!rooms[roomIndex].items[i].isCollected) {
            rooms[roomIndex].items[i].isCollected = 1;
            printf("You have collected the %s!\n", rooms[roomIndex].items[i].name);
            return;
        }
    }
    printf("There are no items to collect in this room.\n");
}

void displayRoom() {
    printf("\nYou are in: %s\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    
    if (rooms[currentRoom].itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
            if (!rooms[currentRoom].items[i].isCollected) {
                printf("- %s\n", rooms[currentRoom].items[i].name);
            }
        }
    }
    printf("\n");
}

void moveRoom(const char* direction) {
    if (strcmp(direction, "north") == 0) {
        if (currentRoom == 0) currentRoom = 4; // Hall to Dungeon
        else if (currentRoom == 1) currentRoom = 0; // Library to Hall
        else {
            printf("You can't move north from here.\n");
        }
    } else if (strcmp(direction, "south") == 0) {
        if (currentRoom == 0) currentRoom = 1; // Hall to Library
        else {
            printf("You can't move south from here.\n");
        }
    } else if (strcmp(direction, "east") == 0) {
        if (currentRoom == 0) currentRoom = 1; // Hall to Library
        else if (currentRoom == 1) currentRoom = 0; // Library to Hall
        else {
            printf("You can't move east from here.\n");
        }
    } else if (strcmp(direction, "west") == 0) {
        if (currentRoom == 1) currentRoom = 2; // Library to Kitchen
        else if (currentRoom == 2) currentRoom = 1; // Kitchen to Library
        else {
            printf("You can't move west from here.\n");
        }
    } else {
        printf("Invalid direction! Try north, south, east, or west.\n");
    }
}

int main() {
    char command[50];
    initializeRooms();

    printf("Welcome to the Adventure Game!\n");
    while (1) {
        displayRoom();
        printf("Enter a command (move <direction>, collect, or exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;

        if (strncmp(command, "move ", 5) == 0) {
            moveRoom(command + 5);
        } else if (strcmp(command, "collect") == 0) {
            collectItem(currentRoom);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command! Try again.\n");
        }
    }
    return 0;
}