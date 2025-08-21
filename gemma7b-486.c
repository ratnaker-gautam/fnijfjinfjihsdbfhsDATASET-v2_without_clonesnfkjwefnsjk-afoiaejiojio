//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5

typedef struct Pacman {
    int x, y;
    char direction;
} Pacman;

Pacman pacman;

void drawBoard(int **board) {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }
}

void movePacman(Pacman *pacman) {
    switch (pacman->direction) {
        case 'w':
            pacman->y--;
            break;
        case 'a':
            pacman->x--;
            break;
        case 's':
            pacman->y++;
            break;
        case 'd':
            pacman->x++;
            break;
    }
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' ', ' ', ' '},
                                {' ', ' ', ' ', ' ', ' '},
                                {' ', ' ', ' ', ' ', ' '},
                                {' ', ' ', ' ', ' ', ' '},
                                {' ', ' ', ' ', ' ', ' '}};

    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 'w';

    drawBoard(board);

    movePacman(&pacman);

    drawBoard(board);

    return 0;
}