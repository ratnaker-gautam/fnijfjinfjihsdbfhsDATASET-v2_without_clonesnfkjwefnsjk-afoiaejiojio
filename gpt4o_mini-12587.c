//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_EVENTS 5

typedef struct {
    char name[20];
    char events[MAX_EVENTS][100];
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].events[0], "A ghost appears! You get scared and run away.");
    strcpy(rooms[0].events[1], "You hear distant whispers. Your heart skips a beat.");
    strcpy(rooms[0].events[2], "A skeleton hangs from the ceiling. It's just a decoration.");
    strcpy(rooms[0].events[3], "You notice an eerie shadow lurking in the corner.");
    strcpy(rooms[0].events[4], "A door creaks open. Do you dare to enter?");

    strcpy(rooms[1].name, "Hallway");
    strcpy(rooms[1].events[0], "You step on a broken floorboard. It echoes!");
    strcpy(rooms[1].events[1], "You see an apparition floating before you.");
    strcpy(rooms[1].events[2], "A spider climbs down from the ceiling.");
    strcpy(rooms[1].events[3], "The lights flicker and go out for a moment.");
    strcpy(rooms[1].events[4], "You find a dusty mirror reflecting your fear.");

    strcpy(rooms[2].name, "Library");
    strcpy(rooms[2].events[0], "Books fly off the shelves! The ghost is angry.");
    strcpy(rooms[2].events[1], "A chilling laughter echoes through the library.");
    strcpy(rooms[2].events[2], "You accidentally knock over a candelabrum!");
    strcpy(rooms[2].events[3], "A book opens by itself, revealing hidden messages.");
    strcpy(rooms[2].events[4], "You smell something rotten as you browse.");

    strcpy(rooms[3].name, "Basement");
    strcpy(rooms[3].events[0], "You hear chains rattling in the dark.");
    strcpy(rooms[3].events[1], "A cold breeze sends shivers down your spine.");
    strcpy(rooms[3].events[2], "You stumble upon an old, dusty coffin.");
    strcpy(rooms[3].events[3], "Something brushes past your leg.");
    strcpy(rooms[3].events[4], "A low growl echoes from the shadows.");

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].events[0], "You find creepy dolls staring at you.");
    strcpy(rooms[4].events[1], "Mysterious footprints lead to a trapdoor.");
    strcpy(rooms[4].events[2], "The roof creaks ominously overhead.");
    strcpy(rooms[4].events[3], "You notice an old photograph of a family that went missing.");
    strcpy(rooms[4].events[4], "A whisper calls your name from the darkness.");
}

void playGame() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);

    int currentRoom = 0;
    char command[10];
    int eventIndex;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are currently in the %s.\n", rooms[currentRoom].name);

    while (1) {
        printf("What would you like to do? (next, previous, quit): ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
                printf("You moved to the %s.\n", rooms[currentRoom].name);
            } else {
                printf("You can't move any further; you are at the end of the house!\n");
            }
        } else if (strcmp(command, "previous") == 0) {
            if (currentRoom > 0) {
                currentRoom--;
                printf("You moved back to the %s.\n", rooms[currentRoom].name);
            } else {
                printf("You can't move back; you are at the entrance!\n");
            }
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
            continue;
        }

        // Generate a random event from the current room
        srand(time(NULL)); // Seed for random number generation
        eventIndex = rand() % MAX_EVENTS;
        printf("Event: %s\n", rooms[currentRoom].events[eventIndex]);
    }
}

int main() {
    playGame();
    return 0;
}