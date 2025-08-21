//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ITEM_NAME_LENGTH 20

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int collected;
} Item;

typedef struct {
    char description[100];
    int hasItem;
} Room;

Room rooms[MAX_ROOMS];
Item ghostRepellent;
int currentRoom = 0;

void initializeGame() {
    // Room descriptions
    strcpy(rooms[0].description, "You are in the Living Room. There's a spooky atmosphere.");
    strcpy(rooms[1].description, "You entered the Kitchen. You feel a chilly breeze.");
    strcpy(rooms[2].description, "You are now in the Bedroom. A shadow lurks.");
    strcpy(rooms[3].description, "You find yourself in the Bathroom. The mirror is foggy.");
    strcpy(rooms[4].description, "You are in the Basement. It smells musty here.");

    // Initialize rooms with items
    for(int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].hasItem = 0; // No items collected initially
    }

    // Initialize ghost repellent
    strcpy(ghostRepellent.name, "Ghost Repellent");
    ghostRepellent.collected = 0;

    // Place the Ghost Repellent in a random room
    srand(time(NULL));
    int itemRoom = rand() % MAX_ROOMS;
    rooms[itemRoom].hasItem = 1;
}

void displayCurrentRoom() {
    printf("\n%s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].hasItem) {
        printf("You see an item here: %s\n", ghostRepellent.name);
    }
}

void moveRoom(int newRoom) {
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        currentRoom = newRoom;
        displayCurrentRoom();
    } else {
        printf("You can't go that way!\n");
    }
}

void collectItem() {
    if (rooms[currentRoom].hasItem) {
        ghostRepellent.collected = 1;
        rooms[currentRoom].hasItem = 0;
        printf("You collected the %s!\n", ghostRepellent.name);
    } else {
        printf("There is nothing to collect here.\n");
    }
}

int checkGameStatus() {
    if (ghostRepellent.collected) {
        printf("You can use the Ghost Repellent to escape the ghost!\n");
        return 1; // Player can escape
    }
    return 0; // Player cannot escape
}

void encounterGhost() {
    printf("A ghost appears!\n");
    if (checkGameStatus()) {
        printf("You use the %s to repel the ghost! You escaped!\n", ghostRepellent.name);
    } else {
        printf("The ghost scares you! GAME OVER.\n");
        exit(0);
    }
}

int main() {
    int choice;

    initializeGame();
    displayCurrentRoom();

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Move to another room\n");
        printf("2. Collect item\n");
        printf("3. Stay here\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number (0-4): ");
                int roomNumber;
                scanf("%d", &roomNumber);
                moveRoom(roomNumber);
                if (rand() % 5 == 0) { // 20% chance to encounter a ghost
                    encounterGhost();
                }
                break;
            case 2:
                collectItem();
                break;
            case 3:
                printf("You stay in the current room. It's quiet here...\n");
                if (rand() % 5 == 0) { // 20% chance to encounter a ghost
                    encounterGhost();
                }
                break;
            case 4:
                printf("Thanks for playing!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}