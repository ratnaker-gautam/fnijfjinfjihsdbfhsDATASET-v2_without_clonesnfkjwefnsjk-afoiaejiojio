//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct PacMan {
    int x, y;
    int direction;
    int speed;
} PacMan;

PacMan pacman;

void initializePacman() {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE / 2;
    pacman.direction = 0;
    pacman.speed = 1;
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x < 0 || pacman.x >= MAP_SIZE) {
        pacman.direction ^= 2;
    }

    if (pacman.y < 0 || pacman.y >= MAP_SIZE) {
        pacman.direction ^= 1;
    }
}

void drawPacman() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    initializePacman();

    for (int i = 0; i < 100; i++) {
        movePacman();
        drawPacman();

        sleep(0.1);
    }

    return 0;
}