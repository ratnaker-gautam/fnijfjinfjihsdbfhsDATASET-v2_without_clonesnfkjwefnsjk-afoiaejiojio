//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define PAC_MAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
    int speed;
} Pacman;

Pacman pacman;

void drawBoard() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O");
            } else if (x == 0 || y == 0) {
                printf("#");
            } else {
                printf(".");
            }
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
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x >= BOARD_SIZE - PAC_MAN_SIZE || pacman.x < 0) {
        pacman.direction = 2;
    }

    if (pacman.y >= BOARD_SIZE - PAC_MAN_SIZE || pacman.y < 0) {
        pacman.direction = 1;
    }
}

int main() {
    srand(time(NULL));

    pacman.x = rand() % BOARD_SIZE;
    pacman.y = rand() % BOARD_SIZE;
    pacman.direction = rand() % 4;
    pacman.speed = 1;

    while (1) {
        drawBoard();
        movePacman();
        sleep(0.1);
    }

    return 0;
}