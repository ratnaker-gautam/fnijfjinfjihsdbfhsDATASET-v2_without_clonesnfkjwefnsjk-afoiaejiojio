//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOM 5
#define MAX_GHOSTS 3

typedef struct {
    char *name;
    int scareFactor;
} Ghost;

typedef struct {
    char *description;
    Ghost *ghosts[MAX_GHOSTS];
    int numGhosts;
} Room;

void initGhosts(Ghost ghosts[]) {
    ghosts[0] = (Ghost){"Phantom Joe", 5};
    ghosts[1] = (Ghost){"Wailing Wendy", 7};
    ghosts[2] = (Ghost){"Chilling Charlie", 4};
}

void initRooms(Room rooms[]) {
    rooms[0] = (Room){"A dark, dusty hallway", {NULL}, 0};
    rooms[1] = (Room){"An eerie living room with cobwebs", {NULL}, 0};
    rooms[2] = (Room){"A spooky kitchen with rattling pans", {NULL}, 0};
    rooms[3] = (Room){"A creepy attic filled with old toys", {NULL}, 0};
    rooms[4] = (Room){"A haunted cellar with ghostly whispers", {NULL}, 0};
}

void generateGhostsInRooms(Room rooms[], Ghost ghosts[], int numGhosts) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOM; i++) {
        int ghostCount = rand() % (numGhosts + 1);
        for (int j = 0; j < ghostCount; j++) {
            int ghostIndex = rand() % numGhosts;
            rooms[i].ghosts[rooms[i].numGhosts++] = &ghosts[ghostIndex];
        }
    }
}

void enterRoom(Room room) {
    printf("You entered: %s\n", room.description);
    if (room.numGhosts > 0) {
        printf("You see the following ghosts:\n");
        for (int i = 0; i < room.numGhosts; i++) {
            printf("- %s (Scare Factor: %d)\n", room.ghosts[i]->name, room.ghosts[i]->scareFactor);
        }
    } else {
        printf("This room appears empty, but you feel a chill in the air...\n");
    }
}

int main() {
    Ghost ghosts[MAX_GHOSTS];
    Room rooms[MAX_ROOM];

    initGhosts(ghosts);
    initRooms(rooms);
    generateGhostsInRooms(rooms, ghosts, MAX_GHOSTS);

    int currentRoom = 0;
    char choice[10];

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You can explore the haunted house's rooms. Type 'next' to go to the next room or 'quit' to leave.\n");

    while (1) {
        enterRoom(rooms[currentRoom]);
        if (currentRoom >= MAX_ROOM - 1) {
            printf("You've reached the last room. \n");
            break;
        }

        printf("What would you like to do? ");
        scanf("%s", choice);
        
        if (strcmp(choice, "next") == 0) {
            currentRoom++;
            printf("\nMoving to the next room...\n");
            usleep(1000000);  // Simulate a brief pause
        } else if (strcmp(choice, "quit") == 0) {
            printf("You chose to leave the haunted house. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please type 'next' or 'quit'.\n");
        }
        printf("\n");
    }

    return 0;
}