//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 50

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

// Initialize board with random values
void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the current state of the board
void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors around a cell
int countLiveNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && ny >= 0 && nx < ROWS && ny < COLS) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

// Update the board based on the rules of the game
void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if (board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3)) {
                nextBoard[i][j] = 0;
            } else if (board[i][j] == 0 && liveNeighbors == 3) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = board[i][j];
            }
        }
    }
}

// Swap the current board with the next board
void swapBoards() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

// Main game loop
int main() {
    initBoard();
    while (1) {
        printBoard();
        updateBoard();
        swapBoards();
        usleep(100000);
    }
    return 0;
}