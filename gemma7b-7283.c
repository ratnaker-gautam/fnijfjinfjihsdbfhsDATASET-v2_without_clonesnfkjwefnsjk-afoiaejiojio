//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
    int x, y;
    char direction;
} Pacman;

Pacman pacman;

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
                printf(". ");
            }
        }
        printf("\n");
    }
}

void movePacman() {
    switch (pacman.direction) {
        case 'w':
            pacman.y--;
            break;
        case 'a':
            pacman.x--;
            break;
        case 's':
            pacman.y++;
            break;
        case 'd':
            pacman.x++;
            break;
    }

    if (pacman.x < 0) {
        pacman.x = 0;
    }
    if (pacman.x >= MAP_SIZE - 1) {
        pacman.x = MAP_SIZE - 1;
    }
    if (pacman.y < 0) {
        pacman.y = 0;
    }
    if (pacman.y >= MAP_SIZE - 1) {
        pacman.y = MAP_SIZE - 1;
    }
}

int main() {
    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 'a';

    drawMap();
    movePacman();
    drawMap();

    return 0;
}