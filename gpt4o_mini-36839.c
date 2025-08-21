//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_INV 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    bool isVisible;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} House;

void initializeHouse(House* house) {
    house->currentRoom = 0;

    // Room 1
    strcpy(house->rooms[0].description, "You are standing in a dimly lit entryway. Shadows lurk in the corners.");
    house->rooms[0].itemCount = 2;
    strcpy(house->rooms[0].items[0].name, "Old Key");
    house->rooms[0].items[0].isVisible = true;
    strcpy(house->rooms[0].items[1].name, "Dusty Book");
    house->rooms[0].items[1].isVisible = true;

    // Room 2
    strcpy(house->rooms[1].description, "You are in a grand but eerie living room filled with cobwebs.");
    house->rooms[1].itemCount = 1;
    strcpy(house->rooms[1].items[0].name, "Cursed Doll");
    house->rooms[1].items[0].isVisible = false; // Initially hidden

    // Room 3
    strcpy(house->rooms[2].description, "You find yourself in a kitchen, the air thick with the scent of rot.");
    house->rooms[2].itemCount = 3;
    strcpy(house->rooms[2].items[0].name, "Rotten Food");
    house->rooms[2].items[0].isVisible = true;
    strcpy(house->rooms[2].items[1].name, "Ghostly Knife");
    house->rooms[2].items[1].isVisible = false; // Initially hidden
    strcpy(house->rooms[2].items[2].name, "Moldy Bread");
    house->rooms[2].items[2].isVisible = true;

    // Room 4
    strcpy(house->rooms[3].description, "You are in a pitch-black basement. You hear whispers all around.");
    house->rooms[3].itemCount = 0;

    // Room 5 - Exit
    strcpy(house->rooms[4].description, "You see the front door, sunlight filters through, you can escape!");
    house->rooms[4].itemCount = 0;
}

void displayCurrentRoom(House* house) {
    printf("\n%s\n", house->rooms[house->currentRoom].description);
    printf("You can see:\n");
    for (int i = 0; i < house->rooms[house->currentRoom].itemCount; i++) {
        if (house->rooms[house->currentRoom].items[i].isVisible) {
            printf("- %s\n", house->rooms[house->currentRoom].items[i].name);
        }
    }
}

void collectItem(House* house, const char* itemName) {
    for (int i = 0; i < house->rooms[house->currentRoom].itemCount; i++) {
        if (strcmp(itemName, house->rooms[house->currentRoom].items[i].name) == 0 && house->rooms[house->currentRoom].items[i].isVisible) {
            // Simulate collecting the item (do nothing in our case)
            printf("You have collected: %s\n", itemName);
            house->rooms[house->currentRoom].items[i].isVisible = false; // Item is now "unavailable"
            return;
        }
    }
    printf("The item '%s' is not visible in this room or doesn't exist!\n", itemName);
}

bool moveToRoom(House* house, int newRoom) {
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        house->currentRoom = newRoom;
        return true;
    }
    return false;
}

int main() {
    House hauntedHouse;
    initializeHouse(&hauntedHouse);
    char command[30];
    
    printf("Welcome to the Haunted House Simulator!\n");

    while (true) {
        displayCurrentRoom(&hauntedHouse);
        printf("\nEnter command (move <room>, collect <item>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "move", 4) == 0) {
            int roomNumber;
            if (sscanf(command + 5, "%d", &roomNumber) == 1) {
                if (moveToRoom(&hauntedHouse, roomNumber - 1)) {
                    printf("You move to room %d.\n", roomNumber);
                } else {
                    printf("That's not a valid room!\n");
                }
            } else {
                printf("Usage: move <room_number>\n");
            }
        } else if (strncmp(command, "collect", 7) == 0) {
            collectItem(&hauntedHouse, command + 8);
        } else if (strcmp(command, "exit") == 0) {
            printf("You have escaped the haunted house!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }
    
    return 0;
}