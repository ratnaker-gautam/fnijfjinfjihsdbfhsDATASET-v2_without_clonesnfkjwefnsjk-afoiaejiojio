//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10
#define GHOUL_SPEED 2
#define ROOM_NUM 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int speed;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = 100;
        ghosts[i].speed = GHOUL_SPEED;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].room = (ghosts[i].room + ghosts[i].speed) % ROOM_NUM;
    }
}

void checkGhostCollisions() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        for (int j = i; j < MAX_GHOULS; j++) {
            if (ghosts[i].room == ghosts[j].room && i != j) {
                ghosts[i].health--;
            }
        }
    }
}

void displayGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("%s is in room %d, health: %d\n", ghosts[i].name, ghosts[i].room, ghosts[i].health);
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 10; i++) {
        moveGhosts();
        checkGhostCollisions();
        displayGhosts();
    }

    return 0;
}