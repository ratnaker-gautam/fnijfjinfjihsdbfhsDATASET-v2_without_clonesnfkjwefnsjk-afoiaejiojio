//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STEPS 10
#define MAX_ITEMS 5

typedef struct {
    char name[20];
    int found;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
} Room;

Room house[3];

void initializeRooms() {
    // Room 1: Entry Hall
    strcpy(house[0].description, "You are in the Entry Hall. There are doors to the left and right.");
    strcpy(house[0].items[0].name, "Flashlight");
    strcpy(house[0].items[1].name, "Map");
    house[0].items[0].found = 0;
    house[0].items[1].found = 0;

    // Room 2: Library
    strcpy(house[1].description, "You are in a dimly lit Library. Books line the walls and there's a strange noise.");
    strcpy(house[1].items[0].name, "Old book");
    house[1].items[0].found = 0;

    // Room 3: Abandoned Room
    strcpy(house[2].description, "You are in an Abandoned Room. Cobwebs hang from the ceiling.");
    strcpy(house[2].items[0].name, "Key");
    house[2].items[0].found = 0;
}

void printRoomDescription(int roomIndex) {
    printf("%s\n", house[roomIndex].description);
    printf("You see:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (house[roomIndex].items[i].found == 0 && strlen(house[roomIndex].items[i].name) > 0) {
            printf("- %s\n", house[roomIndex].items[i].name);
        }
    }
}

void findItem(int roomIndex, char *itemName) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(house[roomIndex].items[i].name, itemName) == 0 && house[roomIndex].items[i].found == 0) {
            house[roomIndex].items[i].found = 1;
            printf("You found a %s!\n", itemName);
            return;
        }
    }
    printf("Item not found in this room.\n");
}

int main() {
    srand(time(NULL));
    initializeRooms();

    int currentRoom = 0;
    char action[30];
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You can move between rooms or find items.\n");

    while (1) {
        printRoomDescription(currentRoom);
        
        printf("What would you like to do? (enter 'exit' to quit, 'move left' or 'move right', 'find <item>')\n");
        fgets(action, sizeof(action), stdin);
        action[strcspn(action, "\n")] = '\0'; // Removing newline character

        if (strcmp(action, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else if (strcmp(action, "move left") == 0) {
            if (currentRoom > 0) {
                currentRoom--;
                printf("You move left into another room.\n");
            } else {
                printf("You can't move left; you're at the first room.\n");
            }
        } else if (strcmp(action, "move right") == 0) {
            if (currentRoom < 2) {
                currentRoom++;
                printf("You move right into another room.\n");
            } else {
                printf("You can't move right; you're at the last room.\n");
            }
        } else if (strncmp(action, "find ", 5) == 0) {
            findItem(currentRoom, action + 5);
        } else {
            printf("Invalid action. Please try again.\n");
        }
    }

    return 0;
}