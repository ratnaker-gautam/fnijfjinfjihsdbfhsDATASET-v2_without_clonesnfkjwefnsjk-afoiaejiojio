//GPT-4o-mini DATASET v1.0 Category: Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

void initRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark cave. There is a shiny stone here.");
    strcpy(rooms[0].items[0].name, "Shiny Stone");
    rooms[0].items[0].collected = 0;
    rooms[0].itemCount = 1;

    strcpy(rooms[1].description, "You are in a forest clearing. There are footprints leading north.");
    strcpy(rooms[1].items[0].name, "Wooden Stick");
    rooms[1].items[0].collected = 0;
    rooms[1].itemCount = 1;

    strcpy(rooms[2].description, "You are in a dusty old library. Books are scattered everywhere.");
    strcpy(rooms[2].items[0].name, "Ancient Tome");
    rooms[2].items[0].collected = 0;
    rooms[2].itemCount = 1;

    strcpy(rooms[3].description, "You are by a bubbling brook. Fish swim in the clear water.");
    strcpy(rooms[3].items[0].name, "Fishing Rod");
    rooms[3].items[0].collected = 0;
    rooms[3].itemCount = 1;

    strcpy(rooms[4].description, "You are at a high cliff. Below you, the ocean waves crash.");
    rooms[4].itemCount = 0; // no items here
}

void printRoom(Room room) {
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("Items available:\n");
        for (int i = 0; i < room.itemCount; i++) {
            if (!room.items[i].collected) {
                printf("- %s\n", room.items[i].name);
            }
        }
    }
}

void collectItem(Room *currentRoom) {
    for (int i = 0; i < currentRoom->itemCount; i++) {
        if (!currentRoom->items[i].collected) {
            printf("You collected the %s!\n", currentRoom->items[i].name);
            currentRoom->items[i].collected = 1;
            return;
        }
    }
    printf("There are no items to collect here.\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    initRooms(rooms);
    int currentRoomIndex = 0;
    char command[20];

    printf("Welcome to the Adventure Game!\n");
    printf("You can type 'explore', 'collect', or 'quit' to exit.\n");

    while (1) {
        printRoom(rooms[currentRoomIndex]);
        printf("What do you want to do? ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            currentRoomIndex++;
            if (currentRoomIndex >= MAX_ROOMS) {
                currentRoomIndex = 0; // Loop back to first room
                printf("You've returned to the cave!\n");
            }
        } else if (strcmp(command, "collect") == 0) {
            collectItem(&rooms[currentRoomIndex]);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command. Try 'explore', 'collect', or 'quit'.\n");
        }
        printf("\n");
    }

    return 0;
}