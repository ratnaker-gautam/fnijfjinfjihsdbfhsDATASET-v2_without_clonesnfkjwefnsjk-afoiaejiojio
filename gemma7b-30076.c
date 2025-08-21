//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

struct Ghost {
    char name[20];
    int room;
    int health;
    int actions;
    int isAlive;
};

void moveGhost(struct Ghost *ghost) {
    switch (ghost->room) {
        case 1:
            ghost->room = 2;
            break;
        case 2:
            ghost->room = 3;
            break;
        case 3:
            ghost->room = 4;
            break;
        case 4:
            ghost->room = 5;
            break;
        case 5:
            ghost->room = 1;
            break;
    }
}

void attackGhost(struct Ghost *ghost) {
    ghost->health--;
    if (ghost->health <= 0) {
        ghost->isAlive = 0;
    }
}

int main() {
    srand(time(NULL));

    struct Ghost ghosts[MAX_GHOULS];
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = 'A' + i;
        ghosts[i].room = 1;
        ghosts[i].health = 100;
        ghosts[i].actions = rand() % 3;
        ghosts[i].isAlive = 1;
    }

    while (1) {
        for (int i = 0; i < MAX_GHOULS; i++) {
            moveGhost(&ghosts[i]);
            attackGhost(&ghosts[i]);
        }

        if (allGhostsDead(ghosts)) {
            printf("The haunted house is at peace.\n");
            break;
        }
    }

    return 0;
}

int allGhostsDead(struct Ghost *ghosts) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].isAlive) {
            return 0;
        }
    }

    return 1;
}