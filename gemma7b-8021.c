//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
    int speed;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = 10;
    pacman.y = 10;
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
}

void drawPacman() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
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

    while (1) {
        movePacman();
        drawPacman();

        if (pacman.x >= BOARD_SIZE - PACMAN_SIZE || pacman.x < 0) {
            pacman.direction = 2;
        }

        if (pacman.y >= BOARD_SIZE - PACMAN_SIZE || pacman.y < 0) {
            pacman.direction = 1;
        }

        sleep(1);
    }

    return 0;
}