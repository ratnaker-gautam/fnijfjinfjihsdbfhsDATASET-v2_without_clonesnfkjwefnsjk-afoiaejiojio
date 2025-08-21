//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5
#define GHOST_SPEED 3

typedef struct Ghost {
    char name[20];
    int x, y;
    int direction;
    int speed;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].x = -1;
        ghosts[i].y = -1;
        ghosts[i].direction = -1;
        ghosts[i].speed = GHOST_SPEED;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        switch (ghosts[i].direction) {
            case 0:
                ghosts[i].y++;
                break;
            case 1:
                ghosts[i].x++;
                break;
            case 2:
                ghosts[i].y--;
                break;
            case 3:
                ghosts[i].x--;
                break;
        }

        if (ghosts[i].x >= 10 || ghosts[i].x <= -10) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }

        if (ghosts[i].y >= 10 || ghosts[i].y <= -10) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }
    }
}

void displayGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost %d: (%d, %d)\n", i + 1, ghosts[i].x, ghosts[i].y);
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    displayGhosts();

    return 0;
}