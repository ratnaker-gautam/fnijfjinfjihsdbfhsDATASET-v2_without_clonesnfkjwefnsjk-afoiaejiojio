//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 100

typedef struct {
    int alive;
    int x;
    int y;
} Cell;

int main() {
    Cell board[BOARD_SIZE][BOARD_SIZE];
    int num_alive = 0;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].alive = 0;
            board[i][j].x = i;
            board[i][j].y = j;
        }
    }

    // Set up the initial state of the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == 0 || i == BOARD_SIZE - 1 || j == 0 || j == BOARD_SIZE - 1) {
                board[i][j].alive = 1;
            }
        }
    }

    // Print the initial state of the board
    printf("Initial state of the board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].alive) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int i = 0; i < 100; i++) {
        // Count the number of alive cells
        num_alive = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j].alive) {
                    num_alive++;
                }
            }
        }

        // Update the state of the board based on the rules of Conway's Game of Life
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                int neighbors = 0;
                if (board[i][j].alive) {
                    // Check the eight neighboring cells
                    if (i > 0 && board[i - 1][j].alive) neighbors++;
                    if (i < BOARD_SIZE - 1 && board[i + 1][j].alive) neighbors++;
                    if (j > 0 && board[i][j - 1].alive) neighbors++;
                    if (j < BOARD_SIZE - 1 && board[i][j + 1].alive) neighbors++;
                    if (i > 0 && j > 0 && board[i - 1][j - 1].alive) neighbors++;
                    if (i > 0 && j < BOARD_SIZE - 1 && board[i - 1][j + 1].alive) neighbors++;
                    if (i < BOARD_SIZE - 1 && j > 0 && board[i + 1][j - 1].alive) neighbors++;
                    if (i < BOARD_SIZE - 1 && j < BOARD_SIZE - 1 && board[i + 1][j + 1].alive) neighbors++;

                    // Apply the rules of Conway's Game of Life
                    if (neighbors < 2 || neighbors > 3) {
                        board[i][j].alive = 0;
                    } else {
                        board[i][j].alive = 1;
                    }
                }
            }
        }

        // Print the updated state of the board
        printf("Iteration %d:\n", i);
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j].alive) {
                    printf("* ");
                } else {
                    printf("  ");
                }
            }
            printf("\n");
        }
    }

    // Clean up
    return 0;
}