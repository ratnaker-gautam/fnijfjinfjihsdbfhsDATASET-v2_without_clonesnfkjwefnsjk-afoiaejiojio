//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x, y;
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
            pacman.x++;
            break;
        case 1:
            pacman.y--;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y++;
            break;
    }
}

void drawPacman() {
    for (int x = 0; x < MAP_SIZE; x++) {
        for (int y = 0; y < MAP_SIZE; y++) {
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
    }

    return 0;
}