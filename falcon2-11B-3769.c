//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    int x, y;
    bool eating;
} Pacman;

typedef struct {
    int x, y;
    bool eating;
} Ghost;

void initPacman(Pacman* pacman, int x, int y) {
    pacman->x = x;
    pacman->y = y;
    pacman->eating = false;
}

void initGhost(Ghost* ghost, int x, int y) {
    ghost->x = x;
    ghost->y = y;
    ghost->eating = false;
}

void printBoard(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void movePacman(Pacman* pacman, int board[3][3]) {
    // Check if Pacman is eating
    if (pacman->eating) {
        if (pacman->x == 0 && pacman->y == 0) {
            pacman->x = 2;
            pacman->y = 2;
        } else if (pacman->x == 2 && pacman->y == 0) {
            pacman->x = 0;
            pacman->y = 2;
        } else if (pacman->x == 2 && pacman->y == 2) {
            pacman->x = 0;
            pacman->y = 0;
        }
    } else {
        if (pacman->x == 0 && pacman->y == 0) {
            pacman->x = 2;
            pacman->y = 0;
        } else if (pacman->x == 2 && pacman->y == 0) {
            pacman->x = 0;
            pacman->y = 0;
        } else if (pacman->x == 2 && pacman->y == 2) {
            pacman->x = 0;
            pacman->y = 2;
        }
    }
}

void moveGhost(Ghost* ghost, int board[3][3]) {
    // Move ghosts
    if (ghost->x == 0 && ghost->y == 0) {
        ghost->x = 2;
        ghost->y = 0;
    } else if (ghost->x == 2 && ghost->y == 0) {
        ghost->x = 0;
        ghost->y = 0;
    } else if (ghost->x == 2 && ghost->y == 2) {
        ghost->x = 0;
        ghost->y = 2;
    }
}

int main() {
    srand(time(0));

    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    Pacman pacman = {0, 0, false};
    Ghost ghost = {0, 0, false};

    initPacman(&pacman, 0, 0);
    initGhost(&ghost, 0, 0);

    while (true) {
        printBoard(board);

        movePacman(&pacman, board);
        moveGhost(&ghost, board);

        if (pacman.x == 2 && pacman.y == 2 && ghost.x == 2 && ghost.y == 2) {
            printf("Pacman wins!\n");
            break;
        }

        if (pacman.x == 0 && pacman.y == 0 && ghost.x == 0 && ghost.y == 0) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}