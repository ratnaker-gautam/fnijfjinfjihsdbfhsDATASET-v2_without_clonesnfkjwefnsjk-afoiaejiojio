//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 50

// Define the maximum number of live cells
#define MAX_LIVE_CELLS 2000

// Define the number of iterations
#define ITERATIONS 100

// Define the current state of the game
int board[GRID_SIZE][GRID_SIZE];

// Initialize the game board with random live cells
void initializeBoard() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the current state of the game board
void printBoard() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors for a given cell
int countLiveNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < GRID_SIZE && y + j >= 0 && y + j < GRID_SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

// Update the game board for the next iteration
void updateBoard() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if (board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && liveNeighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Run the game for a given number of iterations
void runGame(int iterations) {
    initializeBoard();
    for (int i = 0; i < iterations; i++) {
        printBoard();
        updateBoard();
    }
}

int main() {
    runGame(ITERATIONS);
    return 0;
}