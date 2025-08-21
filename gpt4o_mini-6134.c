//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_EXITS 3

typedef struct Room {
    char description[256];
    char exits[MAX_EXITS][50];
    int monster; // 1 if there's a monster, 0 otherwise
} Room;

void initializeRooms(Room rooms[MAX_ROOMS]) {
    strcpy(rooms[0].description, "You enter a dark living room. Cobwebs hang from the corners.");
    strcpy(rooms[0].exits[0], "kitchen");
    strcpy(rooms[0].exits[1], "library");
    strcpy(rooms[0].exits[2], "basement");
    rooms[0].monster = 0;

    strcpy(rooms[1].description, "You find yourself in a spooky kitchen. The furniture is old.");
    strcpy(rooms[1].exits[0], "living room");
    strcpy(rooms[1].exits[1], "cellar");
    strcpy(rooms[1].exits[2], "");
    rooms[1].monster = 1;

    strcpy(rooms[2].description, "You stumble into a dusty library. Books line the walls.");
    strcpy(rooms[2].exits[0], "living room");
    strcpy(rooms[2].exits[1], "dining room");
    strcpy(rooms[2].exits[2], "garden");
    rooms[2].monster = 0;

    strcpy(rooms[3].description, "You are now in a creepy dining room. A long table stands here.");
    strcpy(rooms[3].exits[0], "library");
    strcpy(rooms[3].exits[1], "gallery");
    strcpy(rooms[3].exits[2], "");
    rooms[3].monster = 1;

    strcpy(rooms[4].description, "You enter a chilling garden outside. You hear whispers.");
    strcpy(rooms[4].exits[0], "living room");
    strcpy(rooms[4].exits[1], "");
    strcpy(rooms[4].exits[2], "");
    rooms[4].monster = 0;
}

void printRoom(const Room *room) {
    printf("%s\n", room->description);
    for (int i = 0; i < MAX_EXITS; i++) {
        if (strlen(room->exits[i]) > 0) {
            printf("You can go to the %s.\n", room->exits[i]);
        }
    }
}

void encounterMonster() {
    printf("A ghost appears! You must escape or fight!\n");
    // Simulate encounter
    if (rand() % 2) {
        printf("You bravely fought off the ghost!\n");
    } else {
        printf("You ran away safely!\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    char choice[50];
    int currentRoom = 0; // Starting in the living room

    srand(time(NULL));
    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        printf("\nYou are in the %s.\n", rooms[currentRoom].description);
        if (rooms[currentRoom].monster) {
            encounterMonster();
        }
        printf("Where would you like to go? (Type 'exit' to leave)\n");

        // Get user input
        scanf("%s", choice);
        
        // Check for exit
        if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }

        // Find the next room
        int found = 0;
        for (int i = 0; i < MAX_EXITS; i++) {
            if (strcmp(choice, rooms[currentRoom].exits[i]) == 0) {
                for (int j = 0; j < MAX_ROOMS; j++) {
                    if (strcmp(choice, rooms[j].exits[0]) == 0 || strcmp(choice, rooms[j].exits[1]) == 0 || strcmp(choice, rooms[j].exits[2]) == 0) {
                        currentRoom = j;
                        found = 1;
                        break;
                    }
                }
                break;
            }
        }

        if (!found) {
            printf("You can't go that way!\n");
        }
    }

    return 0;
}