//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x--;
            break;
        case 1:
            pacman.y--;
            break;
        case 2:
            pacman.x++;
            break;
        case 3:
            pacman.y++;
            break;
    }
}

void drawPacman() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == pacman.x && j == pacman.y) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    initializePacman();

    while (1) {
        movePacman();
        drawPacman();

        if (pacman.x == MAP_SIZE - 1) {
            pacman.direction = 2;
        } else if (pacman.x == 0) {
            pacman.direction = 0;
        }

        if (pacman.y == 0) {
            pacman.direction = 3;
        } else if (pacman.y == MAP_SIZE - 1) {
            pacman.direction = 1;
        }

        sleep(1);
    }

    return 0;
}