//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell cells[WIDTH][HEIGHT];
} GameBoard;

void initGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board->cells[i][j].x = i;
            board->cells[i][j].y = j;
            board->cells[i][j].alive = (i % 2 == 0 && j % 2 == 0) ? 1 : 0;
        }
    }
}

void updateGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->cells[i][j].alive) {
                if (board->cells[i][j].x + 1 < WIDTH && board->cells[i][j].alive == board->cells[i][j].x + 1 % 2) {
                    board->cells[i][j].alive = 1;
                } else if (board->cells[i][j].x - 1 >= 0 && board->cells[i][j].alive == board->cells[i][j].x - 1 % 2) {
                    board->cells[i][j].alive = 1;
                } else if (board->cells[i][j].y + 1 < HEIGHT && board->cells[i][j].alive == board->cells[i][j].y + 1 % 2) {
                    board->cells[i][j].alive = 1;
                } else if (board->cells[i][j].y - 1 >= 0 && board->cells[i][j].alive == board->cells[i][j].y - 1 % 2) {
                    board->cells[i][j].alive = 1;
                }
            }
        }
    }
}

void drawGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->cells[i][j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    GameBoard board;
    initGameBoard(&board);

    for (int i = 0; i < 100; i++) {
        updateGameBoard(&board);
        drawGameBoard(&board);
    }

    return 0;
}