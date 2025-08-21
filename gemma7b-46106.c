//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int age;
    float location_x;
    float location_y;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].active = 0;
    }
}

void activateGhost(Ghost *ghost) {
    ghost->active = 1;
}

void moveGhost(Ghost *ghost) {
    // Calculate new location
    ghost->location_x = rand() % 1000;
    ghost->location_y = rand() % 1000;
}

void interactWithGhost(Ghost *ghost) {
    // Randomly choose an action
    switch (rand() % 3) {
        case 0:
            printf("The ghost of %s whispers secrets in your ear.\n", ghost->name);
            break;
        case 1:
            printf("The ghost of %s tries to scare you.\n", ghost->name);
            break;
        case 2:
            printf("The ghost of %s tries to possess you.\n", ghost->name);
            break;
    }
}

int main() {
    initializeGhosts();

    // Create a ghostly atmosphere
    srand(time(NULL));

    // Activate a random ghost
    activateGhost(&ghosts[0]);

    // Move the ghost around
    moveGhost(&ghosts[0]);

    // Interact with the ghost
    interactWithGhost(&ghosts[0]);

    return 0;
}