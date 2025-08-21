//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the board
#define BOARD_SIZE 20

// Define the possible states of a cell
#define ALIVE 1
#define DEAD 0

// Define a function to print the board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]? ALIVE : DEAD);
        }
        printf("\n");
    }
}

// Define a function to simulate the next generation of the board
void simulate(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    // Check all live cells and their neighbors
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            // Check the neighbors
            int numNeighbors = 0;
            if (i > 0) {
                if (board[i - 1][j] == ALIVE) {
                    numNeighbors++;
                }
            }
            if (j > 0) {
                if (board[i][j - 1] == ALIVE) {
                    numNeighbors++;
                }
            }
            if (i < BOARD_SIZE - 1) {
                if (board[i + 1][j] == ALIVE) {
                    numNeighbors++;
                }
            }
            if (j < BOARD_SIZE - 1) {
                if (board[i][j + 1] == ALIVE) {
                    numNeighbors++;
                }
            }

            // Apply the rules
            if (board[i][j] == ALIVE && (numNeighbors < 2 || numNeighbors > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && numNeighbors == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

// Define a function to initialize the board
void initBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Define a function to generate a random initial board
void generateRandomBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (rand() % 2) {
                board[i][j] = ALIVE;
            }
        }
    }
}

// Define a function to read the input board
void readInputBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            scanf("%d", &board[i][j]);
        }
    }
}

// Define the main function
int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);

    // Read the input board
    readInputBoard(board);

    // Print the initial board
    printf("Initial board:\n");
    printBoard(board);
    printf("\n");

    // Simulate the next generation
    for (int i = 0; i < 50; i++) {
        printf("Generation %d:\n", i + 1);
        printBoard(board);
        simulate(board);
        printf("\n");
    }

    // Print the final board
    printf("Final board:\n");
    printBoard(board);

    return 0;
}