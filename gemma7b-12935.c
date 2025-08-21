//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = -1;
        ghosts[i].is_active = 0;
    }
}

void spawnGhost() {
    Ghost new_ghost;
    new_ghost.name[0] = 'A' + rand() % MAX_GHOSTS;
    new_ghost.room = rand() % 5;
    new_ghost.health = rand() % 100;
    new_ghost.is_active = 1;

    ghosts[rand() % MAX_GHOSTS] = new_ghost;
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active) {
            ghosts[i].room = rand() % 5;
        }
    }
}

void hauntHouse() {
    initializeGhosts();
    spawnGhost();
    moveGhosts();

    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active) {
            printf("Ghost %s is haunting room %d!\n", ghosts[i].name, ghosts[i].room);
        }
    }
}

int main() {
    hauntHouse();

    return 0;
}