//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structures for items and rooms
typedef struct {
    char name[30];
    int isCollected;
} Item;

typedef struct {
    char description[100];
    Item items[3];
    int itemCount;
} Room;

// Function prototypes
void initializeRooms(Room rooms[3]);
void displayRoom(Room room);
int collectItem(Room *room, const char *itemName);
int moveToRoom(Room *currentRoom, int nextRoomIndex);

// Main function
int main() {
    Room rooms[3];
    char command[30];
    int currentRoomIndex = 0;

    // Initialize rooms and items
    initializeRooms(rooms);

    printf("Welcome to the Adventure Game!\n");

    // Game loop
    while (1) {
        displayRoom(rooms[currentRoomIndex]);
        printf("Enter a command (collect <item>, move <room>, quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "collect", 7) == 0) {
            char itemName[30];
            sscanf(command + 8, "%s", itemName);
            int isCollected = collectItem(&rooms[currentRoomIndex], itemName);
            if (isCollected) {
                printf("You have collected: %s\n", itemName);
            } else {
                printf("Item not found in this room!\n");
            }
        } else if (strncmp(command, "move", 4) == 0) {
            int nextRoomIndex;
            sscanf(command + 5, "%d", &nextRoomIndex);
            if (moveToRoom(&rooms[currentRoomIndex], nextRoomIndex)) {
                currentRoomIndex = nextRoomIndex;
            } else {
                printf("Invalid room index!\n");
            }
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}

// Function to initialize rooms and their items
void initializeRooms(Room rooms[3]) {
    // Room 0
    strcpy(rooms[0].description, "You are in a dimly lit cave.");
    strcpy(rooms[0].items[0].name, "sword");
    strcpy(rooms[0].items[1].name, "torch");
    rooms[0].itemCount = 2;
    for (int i = 0; i < rooms[0].itemCount; i++) {
        rooms[0].items[i].isCollected = 0; // not collected
    }

    // Room 1
    strcpy(rooms[1].description, "You are in a lush forest.");
    strcpy(rooms[1].items[0].name, "herbs");
    rooms[1].itemCount = 1;
    rooms[1].items[0].isCollected = 0; // not collected

    // Room 2
    strcpy(rooms[2].description, "You are on a mountain top.");
    strcpy(rooms[2].items[0].name, "gemstone");
    rooms[2].itemCount = 1;
    rooms[2].items[0].isCollected = 0; // not collected
}

// Function to display the current room and items
void displayRoom(Room room) {
    printf("\n--- Current Room ---\n");
    printf("%s\n", room.description);
    printf("Items available:\n");
    for (int i = 0; i < room.itemCount; i++) {
        if (!room.items[i].isCollected) {
            printf("- %s\n", room.items[i].name);
        }
    }
}

// Function to collect an item
int collectItem(Room *room, const char *itemName) {
    for (int i = 0; i < room->itemCount; i++) {
        if (strcmp(room->items[i].name, itemName) == 0 && !room->items[i].isCollected) {
            room->items[i].isCollected = 1; // mark as collected
            return 1;
        }
    }
    return 0; // item not found
}

// Function to move to another room
int moveToRoom(Room *currentRoom, int nextRoomIndex) {
    if (nextRoomIndex >= 0 && nextRoomIndex < 3) {
        printf("Moving to room %d...\n", nextRoomIndex);
        return 1; // valid move
    }
    return 0; // invalid move
}