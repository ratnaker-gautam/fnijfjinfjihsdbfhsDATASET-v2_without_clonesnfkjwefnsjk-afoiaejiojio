//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
// Linus Torvalds style
// Game of Life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define BLANK ' '
#define ALIVE '#'

bool isAlive(char board[ROWS][COLS], int row, int col) {
    int alive_neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (row + i < 0 || row + i >= ROWS || col + j < 0 || col + j >= COLS) {
                continue;
            }
            if (board[row + i][col + j] == ALIVE) {
                alive_neighbors++;
            }
        }
    }
    return alive_neighbors == 3 || (alive_neighbors == 2 && board[row][col] == ALIVE);
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = BLANK;
        }
    }

    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = ALIVE;
            }
        }
    }

    printBoard(board);

    while (true) {
        char next_board[ROWS][COLS];
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                next_board[i][j] = isAlive(board, i, j) ? ALIVE : BLANK;
            }
        }
        printBoard(next_board);
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }
    }

    return 0;
}