//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Constants
#define WIDTH 80
#define HEIGHT 25
#define GENERATIONS 1000

// Cell states
#define DEAD 0
#define ALIVE 1

// Board
int board[HEIGHT][WIDTH];

// Function prototypes
void initBoard();
void printBoard();
void updateBoard();
int countNeighbors(int x, int y);

int main() {
    // Initialize the board
    initBoard();

    // Print the initial board
    printBoard();

    // Run the game of life for GENERATIONS generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the board
        updateBoard();

        // Print the new board
        printBoard();
    }

    return 0;
}

// Initialize the board with random values
void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the board to the console
void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

// Update the board according to the rules of the game of life
void updateBoard() {
    int newBoard[HEIGHT][WIDTH];

    // Iterate over all cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of neighbors
            int neighbors = countNeighbors(i, j);

            // Update the cell state
            if (board[i][j] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    newBoard[i][j] = ALIVE;
                } else {
                    newBoard[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    newBoard[i][j] = ALIVE;
                } else {
                    newBoard[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the new board to the old board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Count the number of neighbors of a cell
int countNeighbors(int x, int y) {
    int neighbors = 0;

    // Iterate over the neighboring cells
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // If the cell is within the bounds and is alive, increment the neighbor count
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && board[i][j] == ALIVE) {
                neighbors++;
            }
        }
    }

    // Decrement the neighbor count if the cell is alive (to avoid counting itself)
    if (board[x][y] == ALIVE) {
        neighbors--;
    }

    return neighbors;
}