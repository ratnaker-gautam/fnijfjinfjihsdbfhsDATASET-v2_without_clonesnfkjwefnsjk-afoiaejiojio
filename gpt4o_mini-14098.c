//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int haunted; // 1 if haunted, 0 if not
    char items[MAX_ITEMS][30];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} House;

void initializeHouse(House *house) {
    strcpy(house->rooms[0].name, "The Entryway");
    house->rooms[0].haunted = 0;
    house->rooms[0].itemCount = 0;

    strcpy(house->rooms[1].name, "The Living Room");
    house->rooms[1].haunted = 1;
    strcpy(house->rooms[1].items[0], "Old Portrait");
    house->rooms[1].itemCount = 1;

    strcpy(house->rooms[2].name, "The Kitchen");
    house->rooms[2].haunted = 1;
    strcpy(house->rooms[2].items[0], "Rusty Knife");
    house->rooms[2].itemCount = 1;

    strcpy(house->rooms[3].name, "The Bedroom");
    house->rooms[3].haunted = 0;
    house->rooms[3].itemCount = 0;

    strcpy(house->rooms[4].name, "The Bathroom");
    house->rooms[4].haunted = 1;
    strcpy(house->rooms[4].items[0], "Haunted Mirror");
    house->rooms[4].itemCount = 1;

    strcpy(house->rooms[5].name, "The Attic");
    house->rooms[5].haunted = 1;
    strcpy(house->rooms[5].items[0], "Ghostly Bell");
    house->rooms[5].itemCount = 1;

    strcpy(house->rooms[6].name, "The Basement");
    house->rooms[6].haunted = 1;
    strcpy(house->rooms[6].items[0], "Creepy Doll");
    house->rooms[6].itemCount = 1;

    strcpy(house->rooms[7].name, "The Study");
    house->rooms[7].haunted = 0;
    house->rooms[7].itemCount = 0;

    strcpy(house->rooms[8].name, "The Library");
    house->rooms[8].haunted = 0;
    house->rooms[8].itemCount = 0;

    strcpy(house->rooms[9].name, "The Hallway");
    house->rooms[9].haunted = 1;
    strcpy(house->rooms[9].items[0], "Flickering Candle");
    house->rooms[9].itemCount = 1;

    house->currentRoom = 0; // Start at the entryway
}

void exploreRoom(House *house) {
    Room *current = &house->rooms[house->currentRoom];
    printf("You are in %s.\n", current->name);

    if (current->haunted) {
        printf("Eerie whispers echo around you...\n");
    } else {
        printf("It's quiet and peaceful here.\n");
    }

    if (current->itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < current->itemCount; i++) {
            printf(" - %s\n", current->items[i]);
        }
    } else {
        printf("There's nothing here.\n");
    }
}

void moveToRoom(House *house, int roomIndex) {
    if (roomIndex < 0 || roomIndex >= MAX_ROOMS) {
        printf("Invalid room index!\n");
        return;
    }
    house->currentRoom = roomIndex;
    printf("Moving to %s...\n", house->rooms[roomIndex].name);
}

void playGame() {
    House hauntedHouse;
    initializeHouse(&hauntedHouse);
    
    char command[30];
    while (1) {
        exploreRoom(&hauntedHouse);
        printf("Enter a command (move <room index> / exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "move ", 5) == 0) {
            int roomIndex = atoi(&command[5]);
            moveToRoom(&hauntedHouse, roomIndex);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the haunted house. Goodbye!\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    playGame();
    return 0;
}