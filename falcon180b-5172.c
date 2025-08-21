//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20 // Size of the board

// Function to initialize the board with random values
void initializeBoard(int board[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the current state of the board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors around a cell
int countLiveNeighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;

    // Check the eight neighboring cells
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }

    return count;
}

// Function to update the board based on the current state of the cells
void updateBoard(int board[SIZE][SIZE]) {
    int i, j;
    int newBoard[SIZE][SIZE];

    // Copy the current state of the board to a new board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            newBoard[i][j] = board[i][j];
        }
    }

    // Update the state of each cell based on its live neighbors
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int liveNeighbors = countLiveNeighbors(board, i, j);

            if (liveNeighbors == 3 || (liveNeighbors == 2 && newBoard[i][j] == 1)) {
                newBoard[i][j] = 1;
            } else if (liveNeighbors!= 2 && newBoard[i][j] == 1) {
                newBoard[i][j] = 0;
            }
        }
    }

    // Copy the updated state of the board back to the original board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to run the Game of Life simulation for a specified number of generations
void gameOfLife(int board[SIZE][SIZE], int generations) {
    int i;
    for (i = 0; i < generations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    int board[SIZE][SIZE];

    // Initialize the board with random values
    initializeBoard(board);

    // Run the Game of Life simulation for 10 generations
    gameOfLife(board, 10);

    return 0;
}