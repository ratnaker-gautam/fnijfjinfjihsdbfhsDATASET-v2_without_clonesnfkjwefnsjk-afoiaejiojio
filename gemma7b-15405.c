//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10
#define GHOUL_SPEED 2

typedef struct Ghost {
    char name[20];
    int x, y;
    int direction;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].x = -1;
        ghosts[i].y = -1;
        ghosts[i].direction = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        switch (ghosts[i].direction) {
            case 0:
                ghosts[i].x++;
                break;
            case 1:
                ghosts[i].y++;
                break;
            case 2:
                ghosts[i].x--;
                break;
            case 3:
                ghosts[i].y--;
                break;
        }

        if (ghosts[i].x >= 10 || ghosts[i].x <= 0) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }

        if (ghosts[i].y >= 10 || ghosts[i].y <= 0) {
            ghosts[i].direction = (ghosts[i].direction + 1) % 4;
        }
    }
}

void printGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("%s (%d, %d)\n", ghosts[i].name, ghosts[i].x, ghosts[i].y);
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 100; i++) {
        moveGhosts();
        printGhosts();
        sleep(GHOUL_SPEED);
    }

    return 0;
}