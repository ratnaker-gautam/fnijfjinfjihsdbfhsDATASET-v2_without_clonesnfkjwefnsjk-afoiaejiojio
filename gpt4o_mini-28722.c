//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MONSTER_COUNT 3

typedef struct {
    char *description;
    int hasMonster;
} Room;

void initRooms(Room rooms[]) {
    rooms[0].description = "You enter a dimly lit foyer, cobwebs hang from the ceiling.";
    rooms[0].hasMonster = 0;

    rooms[1].description = "You walk into the kitchen. A loud bang echoes, and a chef's ghost appears!";
    rooms[1].hasMonster = 1;

    rooms[2].description = "You find a dusty library. Books start to fly off the shelves!";
    rooms[2].hasMonster = 1;

    rooms[3].description = "You enter a bedroom. The ghost of a young girl whispers in the corner.";
    rooms[3].hasMonster = 1;

    rooms[4].description = "You've found the attic. Strange shadows dance around you.";
    rooms[4].hasMonster = 0;
}

void surpriseEncounter() {
    const char *surprises[] = {
        "A cold breeze brushes past you, making the hairs on your neck stand.",
        "A picture frame suddenly falls off the wall, shattering on the floor.",
        "You hear faint whispers behind you, but no one is there.",
        "The lights flicker and then go out, plunging you into darkness.",
        "An eerie laughter echoes through the room.",
        "A ghostly hand appears from the wall and reaches for you."
    };
    int index = rand() % (sizeof(surprises) / sizeof(surprises[0]));
    printf("%s\n", surprises[index]);
}

void playGame() {
    Room rooms[MAX_ROOMS];
    initRooms(rooms);

    int currentRoom = 0;
    char choice[10];
    printf("Welcome to the Haunted House Simulator!\n");

    while (currentRoom < MAX_ROOMS) {
        printf("\nRoom %d: %s\n", currentRoom + 1, rooms[currentRoom].description);
        
        if (rooms[currentRoom].hasMonster) {
            printf("Oh no! You've encountered a monster! Do you want to (f)ight or (r)un? ");
        } else {
            printf("This room is safe. Do you want to (e)xplore more rooms or (e)xit? ");
        }

        if (rooms[currentRoom].hasMonster) {
            surpriseEncounter(); // A surprise when encountering monster
        }

        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        if (strcmp(choice, "f") == 0 && rooms[currentRoom].hasMonster) {
            printf("You bravely fight the monster... You managed to scare it away!\n");
            rooms[currentRoom].hasMonster = 0; // Monster is scared away
        } else if (strcmp(choice, "r") == 0 && rooms[currentRoom].hasMonster) {
            printf("You run away screaming.\n");
            currentRoom++; // Move to the next room
        } else if (strcmp(choice, "e") == 0) {
            currentRoom++;
        } else {
            printf("Maybe not a good choice... Try again.\n");
        }
    }

    printf("You have explored all the rooms. Thank you for playing!\n");
}

int main() {
    srand(time(NULL)); // Seed for surprise encounters
    playGame();
    return 0;
}