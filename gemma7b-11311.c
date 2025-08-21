//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void drawBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (pacman.x == i && pacman.y == j) {
                printf("O ");
            } else {
                printf(" " );
            }
        }
        printf("\n");
    }
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.y--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
    }
}

int main() {
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 0;

    drawBoard();

    while (1) {
        movePacman();
        drawBoard();

        if (pacman.x >= BOARD_SIZE - PACMAN_SIZE - 1) {
            pacman.direction = 3;
        } else if (pacman.x <= 0) {
            pacman.direction = 1;
        } else if (pacman.y >= BOARD_SIZE - PACMAN_SIZE - 1) {
            pacman.direction = 0;
        } else if (pacman.y <= 0) {
            pacman.direction = 2;
        }
    }

    return 0;
}