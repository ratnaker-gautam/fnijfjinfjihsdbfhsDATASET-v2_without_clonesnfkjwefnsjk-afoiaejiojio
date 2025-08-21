//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int health;
    int location[2];
    int direction[2];
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].health = 100;
        ghosts[i].location[0] = rand() % 10;
        ghosts[i].location[1] = rand() % 10;
        ghosts[i].direction[0] = rand() % 2;
        ghosts[i].direction[1] = rand() % 2;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        switch (ghosts[i].direction[0]) {
            case 0:
                ghosts[i].location[0]++;
                break;
            case 1:
                ghosts[i].location[0]--;
                break;
        }

        switch (ghosts[i].direction[1]) {
            case 0:
                ghosts[i].location[1]++;
                break;
            case 1:
                ghosts[i].location[1]--;
                break;
        }
    }
}

int main() {
    initializeGhosts();
    moveGhosts();

    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost %s is at (%d, %d)\n", ghosts[i].name, ghosts[i].location[0], ghosts[i].location[1]);
    }

    return 0;
}