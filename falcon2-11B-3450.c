//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define the size of the game board
#define BOARD_SIZE 30

// Define the direction and value of the neighbors for each cell
#define RIGHT 1
#define LEFT 1
#define UP 1
#define DOWN 1
#define NORTHWEST 4
#define NORTHEAST 4
#define SOUTHWEST 4
#define SOUTHEAST 4

// Define the rules of the Game of Life
#define ALIVE 1
#define DEAD 0
#define LIVE_BOUNDARY 1
#define DEAD_BOUNDARY 0
#define LIVING_CELLS (BOARD_SIZE * BOARD_SIZE)

// Function to check the state of a cell
int checkState(int board[BOARD_SIZE][BOARD_SIZE], int x, int y) {
    return board[x][y];
}

// Function to update the state of a cell
void updateState(int board[BOARD_SIZE][BOARD_SIZE], int x, int y, int newState) {
    board[x][y] = newState;
}

// Function to check the number of living cells
int countLivingCells(int board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (checkState(board, i, j) == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to print the board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", checkState(board, i, j));
        }
        printf("\n");
    }
}

// Function to initialize the board
void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Function to generate the next state of the board
void generateNextState(int board[BOARD_SIZE][BOARD_SIZE]) {
    int newBoard[BOARD_SIZE][BOARD_SIZE];

    // Update the state of each cell based on the rules of the Game of Life
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int numLivingNeighbors = 0;
            int numDeadNeighbors = 0;

            // Count the number of living and dead neighbors
            if (checkState(board, i + RIGHT, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i - RIGHT, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + UP, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i - UP, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + DOWN, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i - DOWN, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + NORTHWEST, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + NORTHEAST, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + SOUTHWEST, j) == ALIVE) {
                numLivingNeighbors++;
            }
            if (checkState(board, i + SOUTHEAST, j) == ALIVE) {
                numLivingNeighbors++;
            }

            // Update the state of the cell based on the rules of the Game of Life
            if (checkState(board, i, j) == ALIVE) {
                if (numLivingNeighbors < 2 || numLivingNeighbors > 3) {
                    updateState(newBoard, i, j, DEAD);
                } else {
                    updateState(newBoard, i, j, ALIVE);
                }
            } else {
                if (numLivingNeighbors == 3) {
                    updateState(newBoard, i, j, ALIVE);
                } else {
                    updateState(newBoard, i, j, DEAD);
                }
            }
        }
    }

    // Copy the new state to the original board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to run the Game of Life
void runGameOfLife() {
    // Initialize the board
    int board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);

    // Print the initial state of the board
    printf("Initial state:\n");
    printBoard(board);

    // Print the number of living cells
    printf("Number of living cells: %d\n", countLivingCells(board));

    // Generate the next state of the board
    generateNextState(board);

    // Print the next state of the board
    printf("Next state:\n");
    printBoard(board);

    // Repeat the process for a specified number of iterations
    for (int i = 0; i < 10; i++) {
        generateNextState(board);

        // Print the number of living cells
        printf("Number of living cells: %d\n", countLivingCells(board));

        // Print the next state of the board
        printf("Next state:\n");
        printBoard(board);
    }
}

// Main function
int main() {
    runGameOfLife();
    return 0;
}