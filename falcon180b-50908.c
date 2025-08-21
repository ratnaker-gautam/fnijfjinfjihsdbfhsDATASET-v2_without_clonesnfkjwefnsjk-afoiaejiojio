//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void flipCard(int board[ROWS][COLS], int row, int col) {
    if (board[row][col] == 0) {
        board[row][col] = 1;
    } else {
        board[row][col] = 0;
    }
}

int checkMatch(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS - 1; j++) {
            if (board[i][j] == board[i][j + 1]) {
                return 1;
            }
        }
    }
    for (i = 0; i < COLS; i++) {
        for (j = 0; j < ROWS - 1; j++) {
            if (board[j][i] == board[j + 1][i]) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    int board[ROWS][COLS];
    initBoard(board);
    srand(time(NULL));
    int matches = 0;
    while (matches < 8) {
        int row, col;
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            flipCard(board, row, col);
            matches = checkMatch(board);
        }
    }
    printBoard(board);
    return 0;
}