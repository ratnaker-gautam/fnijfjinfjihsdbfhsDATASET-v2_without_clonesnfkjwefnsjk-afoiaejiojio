//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 40
#define TRUE 1
#define FALSE 0

int board[ROWS][COLS];

// Initialize the board with random values
void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the current state of the board
void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of live neighbors around a cell
int countLiveNeighbors(int x, int y) {
    int count = 0;
    int i, j;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }

    return count;
}

// Update the board based on the current state and rules of the game
void updateBoard() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);

            if (board[i][j] == TRUE && (liveNeighbors < 2 || liveNeighbors > 3)) {
                board[i][j] = FALSE;
            } else if (board[i][j] == FALSE && liveNeighbors == 3) {
                board[i][j] = TRUE;
            }
        }
    }
}

// Main function to run the game
int main() {
    int i, j;

    // Initialize the board
    initBoard();

    // Print the initial state of the board
    printf("Initial state:\n");
    printBoard();

    // Run the game for 5 generations
    for (i = 0; i < 5; i++) {
        // Print the current state of the board
        printf("\nGeneration %d:\n", i + 1);
        printBoard();

        // Update the board
        updateBoard();
    }

    return 0;
}