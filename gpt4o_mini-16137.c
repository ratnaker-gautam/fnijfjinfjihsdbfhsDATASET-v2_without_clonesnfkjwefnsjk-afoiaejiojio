//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_DESCRIPTION 100

typedef struct {
    char name[MAX_DESCRIPTION];
    int isFound;
} Item;

typedef struct {
    char description[MAX_DESCRIPTION];
    Item items[MAX_ITEMS];
    int numItems;
    int isVisited;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dark and dusty hallway. There is a flickering light at the end.");
    rooms[0].numItems = 2;
    strcpy(rooms[0].items[0].name, "Old Key");
    rooms[0].items[0].isFound = 0;
    strcpy(rooms[0].items[1].name, "Family Portrait");
    rooms[0].items[1].isFound = 0;

    strcpy(rooms[1].description, "You entered a room filled with cobwebs. You can hear whispers.");
    rooms[1].numItems = 1;
    strcpy(rooms[1].items[0].name, "Eerie Book");
    rooms[1].items[0].isFound = 0;

    strcpy(rooms[2].description, "You are now in the dining room. A long table is set but the food is rotten.");
    rooms[2].numItems = 1;
    strcpy(rooms[2].items[0].name, "Dusty Plate");
    rooms[2].items[0].isFound = 0;

    strcpy(rooms[3].description, "This is a kitchen. You can smell something strange.");
    rooms[3].numItems = 0;

    strcpy(rooms[4].description, "You find yourself in the attic where the floorboards creak.");
    rooms[4].numItems = 3;
    strcpy(rooms[4].items[0].name, "Mysterious Box");
    rooms[4].items[0].isFound = 0;
    strcpy(rooms[4].items[1].name, "Ancient Doll");
    rooms[4].items[1].isFound = 0;
    strcpy(rooms[4].items[2].name, "Old Photograph");
    rooms[4].items[2].isFound = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].isVisited = 0; // Initialize all rooms as unvisited
    }
}

void displayRoom(Room room) {
    printf("\n%s\n", room.description);
    if (!room.isVisited) {
        printf("You notice the following items:\n");
        for (int i = 0; i < room.numItems; i++) {
            if (!room.items[i].isFound) {
                printf(" - %s\n", room.items[i].name);
            }
        }
    }
}

void visitRoom(int roomIndex) {
    rooms[roomIndex].isVisited = 1;
    displayRoom(rooms[roomIndex]);
}

void searchItem(int roomIndex, const char *itemName) {
    for (int i = 0; i < rooms[roomIndex].numItems; i++) {
        if (strcmp(rooms[roomIndex].items[i].name, itemName) == 0) {
            rooms[roomIndex].items[i].isFound = 1;
            printf("You found the %s!\n", itemName);
            return;
        }
    }
    printf("There is no item called '%s' in this room.\n", itemName);
}

void simulateGame() {
    int currentRoom = 0, running = 1;
    char command[50], itemToSearch[50];
    
    initializeRooms();
    
    printf("Welcome to the Haunted House Simulator!\n");
    
    while (running) {
        visitRoom(currentRoom);
        
        printf("\nEnter 'search <item>' to find an item or 'exit' to leave: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "search", 6) == 0) {
            sscanf(command + 7, "%s", itemToSearch);
            searchItem(currentRoom, itemToSearch);
        } else if (strcmp(command, "exit") == 0) {
            running = 0;
            printf("You decided to leave the haunted house...\n");
        } else {
            printf("Invalid command! Try again.\n");
        }

        // Move to a random room if condition is met
        if (currentRoom < MAX_ROOMS - 1 && rand() % 2) {
            currentRoom++;
        } else if (currentRoom > 0 && rand() % 2) {
            currentRoom--;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random room movement
    simulateGame();
    return 0;
}