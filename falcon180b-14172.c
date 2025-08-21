//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define MATCH 1
#define MISMATCH 0

// Function to initialize the game board
void initializeBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to print the game board
void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check for a match
int checkMatch(int board[ROWS][COLS], int row, int col) {
    if (row < 0 || col < 0 || row >= ROWS || col >= COLS || board[row][col] == 0) {
        return MISMATCH;
    }
    if (board[row][col] == 1) {
        return MATCH;
    }
    board[row][col] = 1;
    return checkMatch(board, row - 1, col - 1) || checkMatch(board, row - 1, col + 1) || checkMatch(board, row + 1, col - 1) || checkMatch(board, row + 1, col + 1);
}

// Function to check for a win
int checkWin(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    initializeBoard(board);
    for (int i = 0; i < ROWS * COLS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (checkMatch(board, row, col) == MATCH) {
            printf("Match found at (%d,%d)\n", row, col);
        }
    }
    if (checkWin(board)) {
        printf("You win!\n");
    } else {
        printf("Game over.\n");
    }
    return 0;
}