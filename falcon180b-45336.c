//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOR_DISTANCE 1

// Declare the 2D array to store the cells
int board[ROWS][COLS];

// Initialize the board with random values
void initializeBoard() {
    srand(time(NULL));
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
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors for a given cell
int countLiveNeighbors(int row, int col) {
    int count = 0;
    for (int i = -NEIGHBOR_DISTANCE; i <= NEIGHBOR_DISTANCE; i++) {
        for (int j = -NEIGHBOR_DISTANCE; j <= NEIGHBOR_DISTANCE; j++) {
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Update the board based on the current state of the cells
void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if (board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && liveNeighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Run the game for a given number of generations
void runGame(int generations) {
    initializeBoard();
    for (int i = 0; i < generations; i++) {
        printBoard();
        updateBoard();
    }
}

int main() {
    runGame(10);
    return 0;
}