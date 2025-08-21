//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    char direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    pacman.direction = 'r';
}

void movePacman() {
    switch (pacman.direction) {
        case 'r':
            pacman.x++;
            break;
        case 'l':
            pacman.x--;
            break;
        case 'u':
            pacman.y--;
            break;
        case 'd':
            pacman.y++;
            break;
    }
}

void drawPacman() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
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

        if (pacman.x == WIDTH - 1) {
            pacman.direction = 'l';
        } else if (pacman.x == 0) {
            pacman.direction = 'r';
        }

        if (pacman.y == HEIGHT - 1) {
            pacman.direction = 'u';
        } else if (pacman.y == 0) {
            pacman.direction = 'd';
        }

        sleep(0.1);
    }

    return 0;
}