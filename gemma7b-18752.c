//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int id;
    int x, y;
    int direction;
    int speed;
} Ghost;

Ghost ghosts[NUM_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].id = i + 1;
        ghosts[i].x = rand() % 10;
        ghosts[i].y = rand() % 10;
        ghosts[i].direction = rand() % 4;
        ghosts[i].speed = rand() % 3 + 1;
    }
}

void moveGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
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

        ghosts[i].x = (ghosts[i].x < 0) ? 0 : ghosts[i].x;
        ghosts[i].x = (ghosts[i].x >= 10) ? 10 : ghosts[i].x;
        ghosts[i].y = (ghosts[i].y < 0) ? 0 : ghosts[i].y;
        ghosts[i].y = (ghosts[i].y >= 10) ? 10 : ghosts[i].y;
    }
}

int main() {
    initializeGhosts();

    while (1) {
        moveGhosts();

        for (int i = 0; i < NUM_GHOSTS; i++) {
            printf("Ghost %d: (%d, %d)\n", ghosts[i].id, ghosts[i].x, ghosts[i].y);
        }

        sleep(1);
    }

    return 0;
}