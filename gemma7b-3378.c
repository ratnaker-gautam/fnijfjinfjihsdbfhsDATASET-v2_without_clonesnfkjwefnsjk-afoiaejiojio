//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2

typedef struct Ghost {
    char name[20];
    int x, y;
    int direction;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].x = rand() % 10;
        ghosts[i].y = rand() % 10;
        ghosts[i].direction = rand() % 4;
        strcpy(ghosts[i].name, "Ghost " + i);
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        switch (ghosts[i].direction) {
            case 0:
                ghosts[i].x++;
                break;
            case 1:
                ghosts[i].x--;
                break;
            case 2:
                ghosts[i].y++;
                break;
            case 3:
                ghosts[i].y--;
                break;
        }

        if (ghosts[i].x < 0 || ghosts[i].x >= 10) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }

        if (ghosts[i].y < 0 || ghosts[i].y >= 10) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }
    }
}

void displayGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("%s is at (%d, %d)\n", ghosts[i].name, ghosts[i].x, ghosts[i].y);
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    displayGhosts();

    return 0;
}