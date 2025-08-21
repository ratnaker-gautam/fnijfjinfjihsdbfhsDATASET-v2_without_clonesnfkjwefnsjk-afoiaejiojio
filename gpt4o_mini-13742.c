//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 3
#define ROOM_COUNT 5

typedef struct {
    char description[100];
    char encounters[MAX_ENTRIES][100];
    int encounterCount;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark hallway. There are doors to the left and right.");
    rooms[0].encounterCount = 3;
    strcpy(rooms[0].encounters[0], "A ghost appears and moans woefully!");
    strcpy(rooms[0].encounters[1], "You hear a whisper behind you, but no one is there.");
    strcpy(rooms[0].encounters[2], "You find an old dusty mirror, but it reflects nothing!");

    strcpy(rooms[1].description, "This room is filled with cobwebs and there is a strange smell.");
    rooms[1].encounterCount = 3;
    strcpy(rooms[1].encounters[0], "A creepy spider drops down from the ceiling.");
    strcpy(rooms[1].encounters[1], "You see a shadow moving in the corner!");
    strcpy(rooms[1].encounters[2], "A skeleton falls from the closet!");

    strcpy(rooms[2].description, "This is an old library, books are scattered everywhere.");
    rooms[2].encounterCount = 3;
    strcpy(rooms[2].encounters[0], "A book flies off the shelf and lands at your feet.");
    strcpy(rooms[2].encounters[1], "The lights flicker and you hear laughter.");
    strcpy(rooms[2].encounters[2], "A cold breeze sweeps through, chilling you to the bone.");

    strcpy(rooms[3].description, "You enter the kitchen, where utensils are rattling.");
    rooms[3].encounterCount = 3;
    strcpy(rooms[3].encounters[0], "A phantom chef tries to serve you a dish.");
    strcpy(rooms[3].encounters[1], "You see blood-stained knives on the table.");
    strcpy(rooms[3].encounters[2], "Ghostly cooking noises fill the air.");

    strcpy(rooms[4].description, "In the garden, tombstones surround you, a graveyard.");
    rooms[4].encounterCount = 3;
    strcpy(rooms[4].encounters[0], "A ghostly figure asks you a riddle.");
    strcpy(rooms[4].encounters[1], "Clouds roll in, and thunder rumbles ominously.");
    strcpy(rooms[4].encounters[2], "You stumble upon a hidden treasure, but it's cursed!");
}

void enterRoom(Room *room) {
    printf("%s\n", room->description);
    int encounterIndex = rand() % room->encounterCount;
    printf("Encounter: %s\n", room->encounters[encounterIndex]);
}

int main() {
    srand(time(NULL));
    Room rooms[ROOM_COUNT];
    initializeRooms(rooms);

    char choice[10];
    int currentRoom = 0;
    
    printf("Welcome to the Haunted House Simulator!\n");
    
    while (1) {
        enterRoom(&rooms[currentRoom]);
        printf("What would you like to do? (go next / go back / quit) ");
        scanf("%s", choice);

        if (strcmp(choice, "go") == 0) {
            char direction[10];
            scanf("%s", direction);

            if (strcmp(direction, "next") == 0) {
                if (currentRoom < ROOM_COUNT - 1) {
                    currentRoom++;
                } else {
                    printf("You are at the end of the hallway! You can't go further.\n");
                }
            } else if (strcmp(direction, "back") == 0) {
                if (currentRoom > 0) {
                    currentRoom--;
                } else {
                    printf("You are already at the starting point.\n");
                }
            } else {
                printf("Invalid direction!\n");
            }
        } else if (strcmp(choice, "quit") == 0) {
            printf("Thank you for visiting the Haunted House! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please type 'go' or 'quit'.\n");
        }
    }

    return 0;
}