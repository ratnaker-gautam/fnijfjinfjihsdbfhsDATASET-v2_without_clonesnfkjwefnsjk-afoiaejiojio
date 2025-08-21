//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x--;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x++;
            break;
        case 3:
            pacman.y--;
            break;
    }
}

void drawPacman() {
    printf("(");
    printf("%d, %d)", pacman.x, pacman.y);
    printf(")");
}

int main() {
    initializePacman();

    for (int i = 0; i < BOARD_SIZE; i++) {
        movePacman();
        drawPacman();
        printf("\n");
    }

    return 0;
}