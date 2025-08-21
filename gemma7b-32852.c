//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_number;
    int health;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_number = 0;
        ghosts[i].health = 0;
        ghosts[i].is_active = 0;
    }
}

void spawnGhost(int room_number) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active == 0) {
            ghosts[i].name[0] = 'A' + i;
            ghosts[i].room_number = room_number;
            ghosts[i].health = 100;
            ghosts[i].is_active = 1;
            return;
        }
    }
    return;
}

void moveGhost(Ghost ghost) {
    int target_room = rand() % 5 + 1;
    if (target_room != ghost.room_number) {
        ghost.room_number = target_room;
    }
}

void interactWithGhost(Ghost ghost) {
    printf("You encounter a ghostly figure named %s in room %d.\n", ghost.name, ghost.room_number);
    printf("The ghost's health is at %d%.\n", ghost.health);

    // Here, you can add your own interaction with the ghost, such as asking questions, making offerings, etc.

    // For example:
    printf("Do you want to talk to the ghost? (Y/N): ");
    char answer = getchar();

    if (answer == 'Y') {
        printf("The ghost speaks: %s\n", ghost.name);
    }

    printf("You flee from the ghostly figure.\n");
}

int main() {
    initializeGhosts();

    int current_room = 1;
    spawnGhost(current_room);

    while (1) {
        moveGhost(ghosts[0]);
        interactWithGhost(ghosts[0]);

        // Check if the ghost has moved to another room.
        if (ghosts[0].room_number != current_room) {
            current_room = ghosts[0].room_number;
            spawnGhost(current_room);
        }

        // You can add your own logic here, such as checking for inventory items, solving puzzles, etc.

        // Press any key to continue.
        getchar();
    }

    return 0;
}