//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_DESC 100

typedef struct {
    char name[20];
    char description[MAX_DESC];
} Item;

typedef struct {
    char name[20];
    char description[MAX_DESC];
    int isAccessible;
} Room;

Room rooms[3];
Item inventory[MAX_ITEMS];
int inventoryCount = 0;
int currentRoom = 0;

// Function Prototypes
void initializeRooms();
void printRoom();
void getInput();
void moveToRoom(int roomIndex);
void pickUpItem(char *itemName);
void printInventory();

int main() {
    initializeRooms();
    printf("Welcome to the Adventure Game!\n");
    printf("You wake up in a mysterious place...\n");

    while (1) {
        printRoom();
        getInput();
    }

    return 0;
}

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "Dark Room");
    strcpy(rooms[0].description, "A dimly lit room filled with eerie sounds. There is a door leading north.");
    rooms[0].isAccessible = 1;

    // Room 2
    strcpy(rooms[1].name, "Bright Room");
    strcpy(rooms[1].description, "A bright room filled with colorful paintings. There is a door leading south.");
    rooms[1].isAccessible = 0;

    // Room 3
    strcpy(rooms[2].name, "Treasure Room");
    strcpy(rooms[2].description, "A room sparkling with gold. A treasure chest sits in the corner. There is a door leading south.");
    rooms[2].isAccessible = 1;

    // Add items to inventory
    strcpy(inventory[0].name, "Golden Key");
    strcpy(inventory[0].description, "An ornate key that seems to fit a treasure chest.");
    inventoryCount = 1;
}

void printRoom() {
    printf("\nYou are in the %s.\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);

    if (currentRoom == 0) {
        printf("You see a Golden Key here.\n");
    }
}

void getInput() {
    char command[20];
    printf("What do you want to do? ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = 0; // Remove trailing newline

    if (strcmp(command, "north") == 0) {
        moveToRoom(1); // Move to Bright Room
    } else if (strcmp(command, "south") == 0) {
        if (currentRoom == 1 && rooms[2].isAccessible) {
            moveToRoom(2); // Move to Treasure Room
        } else {
            printf("You can't go that way!\n");
        }
    } else if (strcmp(command, "take key") == 0) {
        pickUpItem("Golden Key");
    } else if (strcmp(command, "inventory") == 0) {
        printInventory();
    } else {
        printf("Invalid command!\n");
    }
}

void moveToRoom(int roomIndex) {
    if (rooms[roomIndex].isAccessible) {
        currentRoom = roomIndex;
    } else {
        printf("This room is not accessible!\n");
    }
}

void pickUpItem(char *itemName) {
    if (currentRoom == 0 && strcmp(itemName, "Golden Key") == 0) {
        if (inventoryCount < MAX_ITEMS) {
            printf("You pick up the Golden Key.\n");
            inventory[inventoryCount++] = (Item) {"Golden Key", "An ornate key that seems to fit a treasure chest."};
        } else {
            printf("Your inventory is full!\n");
        }
    } else {
        printf("There is no such item to take.\n");
    }
}

void printInventory() {
    if (inventoryCount == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("You have the following items:\n");
        for (int i = 0; i < inventoryCount; i++) {
            printf("- %s: %s\n", inventory[i].name, inventory[i].description);
        }
    }
}