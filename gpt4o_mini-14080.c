//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 20
#define ROOM_NAME_LENGTH 50
#define CLUE_LENGTH 100

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char clue[CLUE_LENGTH];
} Room;

Room mansion[MAX_ROOMS];
int roomCount = 0;
int currentRoom = 0;

void generateMansion() {
    const char *roomNames[] = {
        "Library", "Hall", "Kitchen", "Study", "Ballroom", 
        "Dining Room", "Conservatory", "Greenhouse", "Gallery"
    };
    const char *clues[] = {
        "A mysterious letter from an unknown sender.",
        "Footprints leading to the dark corridor.",
        "A broken vase with a hidden compartment.",
        "An old photograph of the victim.",
        "A key marked with the initials 'J.H.'.",
        "A strange incense scent in the air.",
        "A newspaper clipping from 1910.",
        "An anonymous note with a warning.",
        "A pair of gloves found in a drawer.",
        "An empty bottle of poison."
    };

    srand(time(NULL));
    roomCount = rand() % (MAX_ROOMS / 2) + 5; // Generate between 5 to 10 rooms
    
    for (int i = 0; i < roomCount; i++) {
        strcpy(mansion[i].name, roomNames[i % (sizeof(roomNames) / sizeof(roomNames[0]))]);
        strcpy(mansion[i].clue, clues[i % (sizeof(clues) / sizeof(clues[0]))]);
    }
}

void printCurrentRoom() {
    printf("You are in the %s.\n", mansion[currentRoom].name);
    printf("Clue: %s\n", mansion[currentRoom].clue);
}

void moveToRoom() {
    printf("Rooms available to explore:\n");
    for (int i = 0; i < roomCount; i++) {
        printf("Room %d: %s\n", i + 1, mansion[i].name);
    }

    int choice;
    printf("Which room do you want to go to? (1 to %d): ", roomCount);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > roomCount) {
        printf("Invalid choice! Staying in the same room.\n");
    } else {
        currentRoom = choice - 1;
        printCurrentRoom();
    }
}

void playGame() {
    printf("Welcome to the Sherlock Holmes Mystery!\n\n");
    printCurrentRoom();

    char command[20];
    while (1) {
        printf("Enter 'move' to explore or 'exit' to quit: ");
        scanf("%s", command);
        
        if (strcmp(command, "move") == 0) {
            moveToRoom();
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command! Type 'move' or 'exit'.\n");
        }
    }
}

int main() {
    generateMansion();
    playGame();
    return 0;
}