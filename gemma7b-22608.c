//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 1;
}

void movePacman() {
    switch (pacman.direction) {
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
        case 4:
            pacman.y--;
            break;
    }
}

void drawPacman() {
    printf("(");
    printf("%d, %d)", pacman.x, pacman.y);
    printf(")");
}

void main() {
    initializePacman();

    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        movePacman();
        drawPacman();
        printf("\n");
    }

    return 0;
}