//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

// Initialize the board
void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the board
void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of live neighbors
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            if (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS && board[x + i][y + j]) {
                count++;
            }
        }
    }
    return count;
}

// Apply the rules of the game
void applyRules() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                nextBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = board[i][j];
            }
        }
    }
}

// Copy the next board to the actual board
void copyBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

// Main game loop
int main() {
    srand(time(NULL));
    initBoard();
    while (1) {
        printBoard();
        applyRules();
        copyBoard();
        usleep(100000);
    }
    return 0;
}