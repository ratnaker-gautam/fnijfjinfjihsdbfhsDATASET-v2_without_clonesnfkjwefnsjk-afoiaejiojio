//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10

typedef struct {
    int alive;
    int x;
    int y;
} cell;

cell board[BOARD_SIZE][BOARD_SIZE];

void print_board(void) {
    int i, j;

    printf("+---+---+---+---+---+---+---+---+---+---+\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("| ");
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].alive);
        }
        printf("| ");
        printf("+---+---+---+---+---+---+---+---+---+---+\n");
    }
    printf("+---+---+---+---+---+---+---+---+---+---+\n");
}

void update_board(void) {
    int i, j;
    cell new_cell;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            int neighbours = 0;

            if (i > 0 && j > 0) {
                neighbours += board[i - 1][j - 1].alive;
                neighbours += board[i - 1][j].alive;
                neighbours += board[i - 1][j + 1].alive;
            }

            if (i > 0) {
                neighbours += board[i - 1][j].alive;
            }

            if (j > 0) {
                neighbours += board[i][j - 1].alive;
            }

            if (i < BOARD_SIZE - 1) {
                neighbours += board[i + 1][j].alive;
            }

            if (j < BOARD_SIZE - 1) {
                neighbours += board[i][j + 1].alive;
            }

            if (i < BOARD_SIZE - 1 && j > 0) {
                neighbours += board[i + 1][j - 1].alive;
            }

            if (i < BOARD_SIZE - 1 && j < BOARD_SIZE - 1) {
                neighbours += board[i + 1][j + 1].alive;
            }

            if (i > 0 && j < BOARD_SIZE - 1) {
                neighbours += board[i - 1][j + 1].alive;
            }

            if (i > 0 && j > 0) {
                neighbours += board[i - 1][j - 1].alive;
            }

            if (i < BOARD_SIZE - 1 && j > 0) {
                neighbours += board[i + 1][j - 1].alive;
            }

            if (i > 0 && j > 0 && board[i][j].alive == 1) {
                new_cell.alive = 1;
                if (neighbours < 2 || neighbours > 3) {
                    new_cell.alive = 0;
                }
            } else if (board[i][j].alive == 1 && neighbours == 3) {
                new_cell.alive = 1;
            } else if (board[i][j].alive == 0 && neighbours == 3) {
                new_cell.alive = 1;
            } else if (board[i][j].alive == 0 && neighbours == 2) {
                new_cell.alive = 1;
            } else {
                new_cell.alive = 0;
            }

            board[i][j] = new_cell;
        }
    }
}

int main(void) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].alive = rand() % 2;
            board[i][j].x = i;
            board[i][j].y = j;
        }
    }

    while (1) {
        printf("New generation:\n");
        print_board();
        update_board();
    }

    return 0;
}