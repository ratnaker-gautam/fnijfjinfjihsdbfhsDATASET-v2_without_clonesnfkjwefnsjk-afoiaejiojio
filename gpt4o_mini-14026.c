//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 30
#define MAX_ITEMS 5

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[100];
    int hasItem;
} Room;

typedef struct {
    char name[20];
    int health;
} Player;

Room rooms[MAX_ROOMS];
Player player;
int currentRoomIndex = 0;

void initializeRooms() {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You stand in a grand entrance hall with marble floors. A feel of mystery surrounds you.");
    rooms[0].hasItem = 1;

    strcpy(rooms[1].name, "Treasure Chamber");
    strcpy(rooms[1].description, "The walls are lined with glittering treasures. You can almost taste the wealth.");
    rooms[1].hasItem = 0;

    strcpy(rooms[2].name, "Dark Dungeon");
    strcpy(rooms[2].description, "It's damp and dark, with the scent of mold in the air. You hear whispers echoing.");
    rooms[2].hasItem = 1;

    strcpy(rooms[3].name, "Ancient Library");
    strcpy(rooms[3].description, "Rows of ancient books tower around you. Knowledge waits to be discovered.");
    rooms[3].hasItem = 0;

    strcpy(rooms[4].name, "Secret Passage");
    strcpy(rooms[4].description, "A narrow passageway leads into darkness. It's filled with hidden wonders...");
    rooms[4].hasItem = 1;

    // Initializing more rooms.
}

void displayRoom() {
    printf("\nYou are in the %s\n", rooms[currentRoomIndex].name);
    printf("%s\n", rooms[currentRoomIndex].description);
    if (rooms[currentRoomIndex].hasItem) {
        printf("There is an item here to collect!\n");
    }
}

void moveRoom(int newRoomIndex) {
    if (newRoomIndex >= 0 && newRoomIndex < MAX_ROOMS) {
        currentRoomIndex = newRoomIndex;
    } else {
        printf("You can't go that way!\n");
    }
}

void collectItem() {
    if (rooms[currentRoomIndex].hasItem) {
        printf("You collected an item from the %s.\n", rooms[currentRoomIndex].name);
        rooms[currentRoomIndex].hasItem = 0; // Item collected
    } else {
        printf("There's nothing to collect here.\n");
    }
}

void playerStatus() {
    printf("Name: %s, Health: %d\n", player.name, player.health);
}

void showMenu() {
    printf("\nWhat do you want to do?\n");
    printf("1. Look around\n");
    printf("2. Move to another room (0: Entrance Hall, 1: Treasure Chamber, 2: Dark Dungeon)\n");
    printf("3. Collect item\n");
    printf("4. Check status\n");
    printf("5. Quit\n");
}

int main() {
    srand(time(0));

    // Setting up player
    strcpy(player.name, "Adventurer");
    player.health = 100;

    // Initializing rooms
    initializeRooms();

    int choice;
    while (1) {
        displayRoom();
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("You are in the %s. %s\n", rooms[currentRoomIndex].name, rooms[currentRoomIndex].description);
                break;
            case 2:
                printf("Choose the room number to move: ");
                int newRoomIndex;
                scanf("%d", &newRoomIndex);
                moveRoom(newRoomIndex);
                break;
            case 3:
                collectItem();
                break;
            case 4:
                playerStatus();
                break;
            case 5:
                printf("Thank you for playing!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    return 0;
}