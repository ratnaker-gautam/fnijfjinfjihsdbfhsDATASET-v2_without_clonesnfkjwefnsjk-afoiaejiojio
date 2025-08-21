//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 5
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int hasItem;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Creepy Living Room");
    strcpy(rooms[0].description, "You see dusty old furniture and hear whispers in the air.");
    rooms[0].hasItem = 1;

    strcpy(rooms[1].name, "Dark Kitchen");
    strcpy(rooms[1].description, "The smell of something rotten fills the air. Beware!");
    rooms[1].hasItem = 0;

    strcpy(rooms[2].name, "Spooky Attic");
    strcpy(rooms[2].description, "You find an old chest tainted with cobwebs.");
    rooms[2].hasItem = 1;

    strcpy(rooms[3].name, "Mysterious Basement");
    strcpy(rooms[3].description, "You hear strange noises coming from the shadows. It's chilling!");
    rooms[3].hasItem = 0;

    strcpy(rooms[4].name, "Ghostly Hallway");
    strcpy(rooms[4].description, "Portraits hang crooked on the walls, their eyes seem to follow you.");
    rooms[4].hasItem = 1;
}

void displayRoom(Room room) {
    printf("\nYou are in the %s:\n", room.name);
    printf("%s\n", room.description);
}

void randomEvent() {
    int event = rand() % 3;
    switch (event) {
        case 0:
            printf("A ghost appears and gives you a chilling warning!\n");
            break;
        case 1:
            printf("You hear a loud bang nearby. Be cautious!\n");
            break;
        case 2:
            printf("A spooky whisper fills the air, sending chills down your spine.\n");
            break;
    }
}

int main() {
    Room rooms[NUM_ROOMS];
    initializeRooms(rooms);

    srand(time(NULL));
    int currentRoomIndex = 0;
    char command[10];

    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        displayRoom(rooms[currentRoomIndex]);

        if (rooms[currentRoomIndex].hasItem) {
            printf("You found an item! Would you like to take it? (yes/no): ");
            fgets(command, sizeof(command), stdin);
            if (strncmp(command, "yes", 3) == 0) {
                rooms[currentRoomIndex].hasItem = 0;
                printf("You have taken the item!\n");
            } else {
                printf("You chose to leave the item behind.\n");
            }
        }

        randomEvent();

        printf("\nWhat do you want to do? (move/exit): ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "exit", 4) == 0) {
            printf("You have exited the haunted house. Goodbye!\n");
            break;
        } else if (strncmp(command, "move", 4) == 0) {
            currentRoomIndex = (currentRoomIndex + 1) % NUM_ROOMS; // Loop through rooms
            printf("Moving to next room...\n");
        } else {
            printf("Invalid command. Please type 'move' or 'exit'.\n");
        }
    }

    return 0;
}