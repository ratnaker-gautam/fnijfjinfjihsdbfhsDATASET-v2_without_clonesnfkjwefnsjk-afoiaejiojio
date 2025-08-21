//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == 0 || y == 0 || x == MAP_WIDTH - 1 || y == MAP_HEIGHT - 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.y--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
    }

    if (pacman.x < 0 || pacman.x >= MAP_WIDTH - PACMAN_SIZE) {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= MAP_HEIGHT - PACMAN_SIZE) {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main() {
    time_t t = time(NULL);
    srand(t);

    pacman.x = rand() % MAP_WIDTH;
    pacman.y = rand() % MAP_HEIGHT;
    pacman.direction = rand() % 4;

    while (1) {
        drawMap();
        movePacman();

        sleep(0.1);
    }

    return 0;
}