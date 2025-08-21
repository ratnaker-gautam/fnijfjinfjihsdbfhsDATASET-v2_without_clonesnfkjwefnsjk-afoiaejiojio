//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_GHOSTS 10
#define GHOST_SPEED 5

typedef struct Ghost {
    char name[20];
    int x, y;
    int speed_x, speed_y;
    int timer;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].x = -1;
        ghosts[i].y = -1;
        ghosts[i].speed_x = 0;
        ghosts[i].speed_y = 0;
        ghosts[i].timer = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x += ghosts[i].speed_x * time(NULL) / 1000;
        ghosts[i].y += ghosts[i].speed_y * time(NULL) / 1000;

        if (ghosts[i].x < 0 || ghosts[i].x >= 10) {
            ghosts[i].speed_x *= -1;
        }

        if (ghosts[i].y < 0 || ghosts[i].y >= 10) {
            ghosts[i].speed_y *= -1;
        }

        ghosts[i].timer++;
        if (ghosts[i].timer >= 10) {
            ghosts[i].timer = 0;
            ghosts[i].speed_x = rand() % GHOST_SPEED;
            ghosts[i].speed_y = rand() % GHOST_SPEED;
        }
    }
}

void drawGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost %d: (%d, %d)\n", i + 1, ghosts[i].x, ghosts[i].y);
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    drawGhosts();

    return 0;
}