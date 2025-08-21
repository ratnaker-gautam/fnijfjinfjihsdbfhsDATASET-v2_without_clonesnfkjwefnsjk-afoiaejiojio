//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int hasMonster;
    int visited;
} Room;

void initializeRooms(Room rooms[]) {
    const char* names[] = {
        "The Creepy Hallway",
        "The Dark Living Room",
        "The Spooky Kitchen",
        "The Haunted Bedroom",
        "The Abandoned Basement"
    };

    for (int i = 0; i < MAX_ROOMS; i++) {
        strncpy(rooms[i].name, names[i], MAX_NAME_LEN);
        rooms[i].hasMonster = rand() % 2; // 50% chance of having a monster
        rooms[i].visited = 0;
    }
}

void printRoomDescription(const Room* room) {
    printf("You entered: %s\n", room->name);
    if (room->hasMonster) {
        printf("Oh no! There's a monster here!\n");
    } else {
        printf("It's eerily quiet... but safe for now.\n");
    }
}

void chooseAction() {
    printf("What do you want to do?\n");
    printf("1. Explore another room\n");
    printf("2. Check your inventory\n");
    printf("3. Quit\n");
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);

    int currentRoomIndex = 0;
    int gameRunning = 1;
    char actionChoice;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You find yourself in a spooky house filled with many rooms...\n");

    while (gameRunning) {
        printRoomDescription(&rooms[currentRoomIndex]);
        rooms[currentRoomIndex].visited = 1;

        // Choose the next action
        chooseAction();
        scanf(" %c", &actionChoice);

        switch (actionChoice) {
            case '1':
                // Move to another room
                if (currentRoomIndex < MAX_ROOMS - 1) {
                    currentRoomIndex++;
                } else {
                    printf("You've visited all the rooms. Time to leave the haunted house!\n");
                    gameRunning = 0;
                }
                break;

            case '2':
                // Inventory check (Placeholder for future features)
                printf("You have no items in your inventory... yet.\n");
                break;

            case '3':
                printf("Thank you for playing! Escaping the haunting...\n");
                gameRunning = 0;
                break;

            default:
                printf("Invalid choice! Please select again.\n");
        }
    }
    
    printf("Game Over. You explored %d rooms out of %d.\n", currentRoomIndex + 1, MAX_ROOMS);
    return 0;
}