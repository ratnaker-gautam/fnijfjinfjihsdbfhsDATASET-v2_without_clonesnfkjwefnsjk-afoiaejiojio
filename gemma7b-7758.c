//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 20
#define SCREEN_HEIGHT 20

#define PACMAN_SIZE 5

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
    for (int y = pacman.y; y < SCREEN_HEIGHT && y - pacman.y < PACMAN_SIZE; y++) {
        for (int x = pacman.x; x < SCREEN_WIDTH && x - pacman.x < PACMAN_SIZE; x++) {
            printf("o");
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

void handleInput() {
    int input = getchar();

    switch (input) {
        case 'w':
            pacman.direction = 1;
            break;
        case 'a':
            pacman.direction = 2;
            break;
        case 's':
            pacman.direction = 3;
            break;
        case 'd':
            pacman.direction = 0;
            break;
    }
}

int main() {
    initializePacman();

    while (1) {
        drawPacman();
        movePacman();
        handleInput();
    }

    return 0;
}