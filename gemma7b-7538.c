//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;
}

void drawMap() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (x == 0 || x == MAP_SIZE - 1) {
                printf("|| ");
            } else if (y == 0) {
                printf("|| ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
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
}

int main() {
    initializePacman();

    while (1) {
        drawMap();
        movePacman();

        if (pacman.x == 0 || pacman.x == MAP_SIZE - 1) {
            pacman.direction = (pacman.direction + 1) % 4;
        }

        if (pacman.y == 0) {
            pacman.direction = (pacman.direction + 1) % 4;
        }

        if (pacman.x == 5 && pacman.y == 5) {
            break;
        }

        sleep(1);
    }

    return 0;
}