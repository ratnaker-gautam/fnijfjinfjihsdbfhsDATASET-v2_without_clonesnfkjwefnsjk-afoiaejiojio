//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 10
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    char direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 'R';
}

void movePacman() {
    switch (pacman.direction) {
        case 'R':
            pacman.x++;
            break;
        case 'L':
            pacman.x--;
            break;
        case 'U':
            pacman.y--;
            break;
        case 'D':
            pacman.y++;
            break;
    }
}

void drawPacman() {
    int x, y;
    for (x = 0; x < MAP_SIZE; x++) {
        for (y = 0; y < MAP_SIZE; y++) {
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