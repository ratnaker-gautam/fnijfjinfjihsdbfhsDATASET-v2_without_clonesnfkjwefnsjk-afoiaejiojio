//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int mood;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = 100;
        ghosts[i].mood = 0;
    }
}

void spawnGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = 'A' + i;
        ghosts[i].room = rand() % 5;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        int targetRoom = rand() % 5;
        if (targetRoom != ghosts[i].room) {
            ghosts[i].room = targetRoom;
        }
    }
}

void attackGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].health > 0) {
            ghosts[i].health -= rand() % 10;
        }
    }
}

void checkGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].health <= 0) {
            ghosts[i].mood = 1;
        }
    }
}

int main() {
    initializeGhosts();
    spawnGhosts();
    moveGhosts();
    attackGhosts();
    checkGhosts();

    return 0;
}