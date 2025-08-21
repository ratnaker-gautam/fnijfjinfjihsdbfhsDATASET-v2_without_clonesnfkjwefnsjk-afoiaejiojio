//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int type;
    int health;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].type = -1;
        ghosts[i].health = 0;
    }
}

void spawnGhost() {
    int room = rand() % 5;
    int type = rand() % 3;

    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            ghosts[i].name[0] = 'A' + i;
            ghosts[i].room = room;
            ghosts[i].type = type;
            ghosts[i].health = 100;
            break;
        }
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        int direction = rand() % 4;

        switch (direction) {
            case 0:
                ghosts[i].room--;
                break;
            case 1:
                ghosts[i].room++;
                break;
            case 2:
                ghosts[i].room *= 2;
                break;
            case 3:
                ghosts[i].room /= 2;
                break;
        }
    }
}

void interactWithGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].health <= 0) {
            ghosts[i].name[0] = '\0';
            ghosts[i].room = -1;
            ghosts[i].type = -1;
            ghosts[i].health = 0;
        }
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 10; i++) {
        spawnGhost();
        moveGhosts();
        interactWithGhosts();
    }

    return 0;
}