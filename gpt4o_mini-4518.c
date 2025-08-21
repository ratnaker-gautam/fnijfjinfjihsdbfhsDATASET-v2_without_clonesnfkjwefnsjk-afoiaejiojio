//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define NUM_ROOMS 5
#define ROOM_NAME_LENGTH 20
#define MAX_ITEM_LENGTH 30

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char item[MAX_ITEM_LENGTH];
    int hasMonster;
} Room;

typedef struct {
    Room rooms[NUM_ROOMS];
    int currentRoomIndex;
} House;

void initializeRooms(House *house) {
    const char* roomNames[NUM_ROOMS] = {"Entrance", "Library", "Kitchen", "Cellar", "Attic"};
    const char* items[NUM_ROOMS] = {"Key", "Book of Shadows", "Potion", "Skeleton Key", "Cursed Doll"};

    for (int i = 0; i < NUM_ROOMS; i++) {
        strncpy(house->rooms[i].name, roomNames[i], ROOM_NAME_LENGTH);
        strncpy(house->rooms[i].item, items[i], MAX_ITEM_LENGTH);
        house->rooms[i].hasMonster = rand() % 2; // Randomly assign a monster (0 or 1)
    }

    house->currentRoomIndex = 0; // Start in the Entrance
}

void displayRoomDescription(House *house) {
    Room *currentRoom = &house->rooms[house->currentRoomIndex];
    printf("\nYou are in the %s.\n", currentRoom->name);
    if (currentRoom->hasMonster) {
        printf("A monster lurks here! Be careful!\n");
    } else {
        printf("It's quiet here. You can explore...\n");
    }
    printf("You see a %s here.\n", currentRoom->item);
}

void displayMenu() {
    printf("\nWhat would you like to do?\n");
    printf("1. Look around\n");
    printf("2. Move to another room\n");
    printf("3. Take the item\n");
    printf("4. Exit\n");
}

void takeItem(House *house) {
    Room *currentRoom = &house->rooms[house->currentRoomIndex];
    printf("You take the %s.\n", currentRoom->item);
    currentRoom->item[0] = '\0'; // Item is now gone
}

void moveToRoom(House *house) {
    int nextRoom;
    printf("Which room do you want to go to? (0 - Entrance, 1 - Library, 2 - Kitchen, 3 - Cellar, 4 - Attic): ");
    scanf("%d", &nextRoom);
    
    if (nextRoom >= 0 && nextRoom < NUM_ROOMS) {
        house->currentRoomIndex = nextRoom;
    } else {
        printf("Invalid room choice! Please select a valid room number.\n");
    }
}

int main() {
    srand(time(NULL));
    House hauntedHouse;
    initializeRooms(&hauntedHouse);
    
    while (1) {
        displayRoomDescription(&hauntedHouse);
        displayMenu();
        
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayRoomDescription(&hauntedHouse);
                break;
            case 2:
                moveToRoom(&hauntedHouse);
                break;
            case 3:
                takeItem(&hauntedHouse);
                break;
            case 4:
                printf("Exiting the haunted house. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}