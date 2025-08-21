//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2

typedef struct Ghost {
    char name[20];
    int health;
    int location[2];
    int direction[2];
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].health = 100;
        ghosts[i].location[0] = rand() % 10;
        ghosts[i].location[1] = rand() % 10;
        ghosts[i].direction[0] = rand() % 2;
        ghosts[i].direction[1] = rand() % 2;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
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

void checkForCollisions() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        for (int j = 0; j < MAX_GHOULS; j++) {
            if (i != j && ghosts[i].location[0] == ghosts[j].location[0] && ghosts[i].location[1] == ghosts[j].location[1] && ghosts[i].health > 0 && ghosts[j].health > 0) {
                ghosts[i].health--;
                ghosts[j].health--;
            }
        }
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    checkForCollisions();

    return 0;
}