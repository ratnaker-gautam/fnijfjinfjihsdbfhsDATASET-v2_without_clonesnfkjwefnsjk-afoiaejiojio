//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 100

typedef struct {
    int x;
    int y;
    bool alive;
} Cell;

// Function to print the board
void printBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].alive) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of living cells
int countAlive(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].alive) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the board based on the rules of the Game of Life
void updateBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int aliveNeighbors = 0;

            // Count the number of living neighbors
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }

                    int newX = i + dx;
                    int newY = j + dy;

                    // Check if the neighbor is within the board bounds
                    if (newX >= 0 && newX < BOARD_SIZE && newY >= 0 && newY < BOARD_SIZE) {
                        // Check if the neighbor is alive
                        if (board[newX][newY].alive) {
                            aliveNeighbors++;
                        }
                    }
                }
            }

            // Update the cell based on the number of living neighbors
            if (board[i][j].alive) {
                if (aliveNeighbors < 2 || aliveNeighbors > 3) {
                    board[i][j].alive = false;
                }
            } else {
                if (aliveNeighbors == 3) {
                    board[i][j].alive = true;
                }
            }
        }
    }
}

// Function to generate a random board
void generateRandomBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].alive = rand() % 2 == 0;
        }
    }
}

// Function to play a single game of the Game of Life
void playGame(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].alive) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("\n");

    updateBoard(board);

    printBoard(board);
}

int main() {
    Cell board[BOARD_SIZE][BOARD_SIZE];
    generateRandomBoard(board);

    while (true) {
        playGame(board);
        printf("Press any key to continue or q to quit...\n");
        getchar();
    }

    return 0;
}