//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room;
    int state;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].active = 0;
    }
}

void activateGhost(int room) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room == room) {
            ghosts[i].active = 1;
        }
    }
}

void scarePlayer() {
    printf("Suddenly, a cold wind blows through the halls, and the hairs on your neck stand on end.\n");
    printf("You hear footsteps approaching, but they fade into silence before you can turn around.\n");
    printf("A feeling of dread washes over you as you sense a presence lurking in the shadows.\n");
    printf("Do you want to run or hide?\n");
}

int main() {

    initializeGhosts();

    // Simulate haunted house environment
    activateGhost(1);
    activateGhost(3);
    activateGhost(5);

    // Player's turn
    scarePlayer();

    return 0;
}