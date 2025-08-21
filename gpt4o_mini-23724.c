//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: accurate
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
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of a mysterious cave.");
    rooms[0].itemCount = 0;

    strcpy(rooms[1].name, "Hall");
    strcpy(rooms[1].description, "You are in a wide hall with shimmering walls.");
    rooms[1].itemCount = 0;

    strcpy(rooms[2].name, "Treasure Room");
    strcpy(rooms[2].description, "You see a pile of gold but it's guarded by a dragon!");
    rooms[2].itemCount = 0;

    strcpy(rooms[3].name, "Library");
    strcpy(rooms[3].description, "Ancient books line the walls.");
    rooms[3].itemCount = 0;

    strcpy(rooms[4].name, "Exit");
    strcpy(rooms[4].description, "You've found the way out. Congratulations!");
    rooms[4].itemCount = 0;
}

void addItemToRoom(Room *room, const char *itemName) {
    if (room->itemCount < MAX_ITEMS) {
        strcpy(room->items[room->itemCount].name, itemName);
        room->items[room->itemCount].collected = 0;
        room->itemCount++;
    } else {
        printf("Room is full of items!\n");
    }
}

void displayRoom(const Room *room) {
    printf("\nYou are in: %s\n", room->name);
    printf("%s\n", room->description);
    printf("Items in this room:\n");
    for (int i = 0; i < room->itemCount; i++) {
        printf("- %s\n", room->items[i].name);
    }
}

void collectItem(Room *room, const char *itemName) {
    for (int i = 0; i < room->itemCount; i++) {
        if (strcmp(room->items[i].name, itemName) == 0 && room->items[i].collected == 0) {
            room->items[i].collected = 1;
            printf("You collected: %s\n", itemName);
            return;
        }
    }
    printf("Item not found or already collected.\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    
    // Adding items to rooms
    addItemToRoom(&rooms[0], "Lantern");
    addItemToRoom(&rooms[1], "Spellbook");
    addItemToRoom(&rooms[2], "Gold Coin");
    addItemToRoom(&rooms[3], "Map");

    int currentRoom = 0;
    char command[20];

    while (1) {
        displayRoom(&rooms[currentRoom]);

        printf("Enter a command (collect [item], go [room], quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "collect ", 8) == 0) {
            collectItem(&rooms[currentRoom], command + 8);
        } else if (strncmp(command, "go ", 3) == 0) {
            if (strcmp(command + 3, "Entrance") == 0) currentRoom = 0;
            else if (strcmp(command + 3, "Hall") == 0) currentRoom = 1;
            else if (strcmp(command + 3, "Treasure Room") == 0) currentRoom = 2;
            else if (strcmp(command + 3, "Library") == 0) currentRoom = 3;
            else if (strcmp(command + 3, "Exit") == 0) {
                currentRoom = 4;
                printf("You have exited the cave. Game Over!\n");
                break;
            } else {
                printf("Room not found!\n");
            }
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}