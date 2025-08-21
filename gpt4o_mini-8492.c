//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    int collected;
} Item;

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A grand hall with marble floors and large chandeliers. You see a key and a map.");
    strcpy(rooms[0].items[0].name, "Key");
    rooms[0].items[0].collected = 0;
    strcpy(rooms[0].items[1].name, "Map");
    rooms[0].items[1].collected = 0;
    rooms[0].itemCount = 2;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "A quiet library filled with ancient books. A dusty old tome lies on the table.");
    strcpy(rooms[1].items[0].name, "Tome");
    rooms[1].items[0].collected = 0;
    rooms[1].itemCount = 1;

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "A large kitchen with a delightful smell. You find a potion on the counter.");
    strcpy(rooms[2].items[0].name, "Potion");
    rooms[2].items[0].collected = 0;
    rooms[2].itemCount = 1;

    strcpy(rooms[3].name, "Dungeon");
    strcpy(rooms[3].description, "A dark and damp dungeon. An eerie silence surrounds you.");
    rooms[3].itemCount = 0;

    strcpy(rooms[4].name, "Treasure Room");
    strcpy(rooms[4].description, "A room glittering with treasures. You can see a chest in the corner.");
    rooms[4].itemCount = 0;
}

void displayCurrentRoom() {
    printf("\nYou are in: %s\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].itemCount > 0) {
        printf("Items available:\n");
        for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
            if (!rooms[currentRoom].items[i].collected) {
                printf(" - %s\n", rooms[currentRoom].items[i].name);
            }
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void collectItem() {
    if (rooms[currentRoom].itemCount == 0) {
        printf("There are no items to collect in this room.\n");
        return;
    }
    
    char itemName[MAX_LENGTH];
    printf("Enter the name of the item to collect: ");
    scanf("%s", itemName);
    
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (strcmp(rooms[currentRoom].items[i].name, itemName) == 0) {
            if (!rooms[currentRoom].items[i].collected) {
                rooms[currentRoom].items[i].collected = 1;
                printf("You have collected the %s.\n", rooms[currentRoom].items[i].name);
                return;
            } else {
                printf("You've already collected the %s.\n", rooms[currentRoom].items[i].name);
                return;
            }
        }
    }
    printf("Item not found.\n");
}

void moveToRoom() {
    int newRoom;
    printf("Enter the room number (0-4) to move to: ");
    scanf("%d", &newRoom);
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        currentRoom = newRoom;
        displayCurrentRoom();
    } else {
        printf("Invalid room number. You remain in the current room.\n");
    }
}

int main() {
    srand(time(0));  // Seed for random number generation
    initializeRooms();
    displayCurrentRoom();

    char command[MAX_LENGTH];
    while (1) {
        printf("\nWhat would you like to do? (collect/move/exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "move") == 0) {
            moveToRoom();
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
    return 0;
}