//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int haunt_level;
    int location_x;
    int location_y;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].active = 0;
    }
}

void spawnGhost() {
    int random_index = rand() % MAX_GHOULS;
    if (ghosts[random_index].active == 0) {
        ghosts[random_index].active = 1;
        ghosts[random_index].name[0] = 'A' + random_index;
        ghosts[random_index].haunt_level = rand() % 3;
        ghosts[random_index].location_x = rand() % 10;
        ghosts[random_index].location_y = rand() % 10;
    }
}

void updateGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].active) {
            ghosts[i].location_x = rand() % 10;
            ghosts[i].location_y = rand() % 10;
        }
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 10; i++) {
        spawnGhost();
        updateGhosts();
    }

    return 0;
}