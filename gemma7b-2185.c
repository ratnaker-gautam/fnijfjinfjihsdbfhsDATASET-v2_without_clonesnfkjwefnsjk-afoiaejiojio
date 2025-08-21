//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 25

#define PACMAN_WIDTH 10
#define PACMAN_HEIGHT 10

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = SCREEN_WIDTH / 2;
    pacman.y = SCREEN_HEIGHT - 1;
    pacman.direction = 0;
}

void drawPacman() {
    for (int y = pacman.y; y < pacman.y + PACMAN_HEIGHT; y++) {
        for (int x = pacman.x; x < pacman.x + PACMAN_WIDTH; x++) {
            printf("#");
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

int main() {
    initializePacman();

    while (1) {
        drawPacman();
        movePacman();

        if (pacman.x == SCREEN_WIDTH - 1) {
            pacman.direction = 1;
        } else if (pacman.x == 0) {
            pacman.direction = 2;
        } else if (pacman.y == 0) {
            pacman.direction = 3;
        }

        sleep(0.1);
    }

    return 0;
}