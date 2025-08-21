//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: high level of detail
/*
 * game_of_life.c
 *
 * A simple implementation of the Game of Life in C.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the size of the game board
#define SIZE 10

// Define the number of iterations to run
#define ITERATIONS 100

// Define the cell state (alive or dead)
typedef enum { DEAD, ALIVE } cell_state_t;

// Define the game board structure
typedef struct {
    cell_state_t cells[SIZE][SIZE];
} game_board_t;

// Function prototypes
void print_board(game_board_t *board);
void update_board(game_board_t *board);

int main() {
    // Initialize the game board
    game_board_t board;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board.cells[i][j] = DEAD;
        }
    }

    // Randomly set some cells to alive
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        board.cells[row][col] = ALIVE;
    }

    // Print the initial board state
    print_board(&board);

    // Run the game for the specified number of iterations
    for (int i = 0; i < ITERATIONS; i++) {
        update_board(&board);
        print_board(&board);
    }

    return 0;
}

// Update the game board by applying the rules of the Game of Life
void update_board(game_board_t *board) {
    // Loop through each cell and update its state
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int row = -1; row <= 1; row++) {
                for (int col = -1; col <= 1; col++) {
                    if (i + row >= 0 && i + row < SIZE && j + col >= 0 && j + col < SIZE &&
                        (row != 0 || col != 0)) {
                        alive_neighbors += board->cells[i + row][j + col] == ALIVE;
                    }
                }
            }

            // Update the cell state based on the number of alive neighbors
            if (board->cells[i][j] == ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    board->cells[i][j] = DEAD;
                }
            } else {
                if (alive_neighbors == 3) {
                    board->cells[i][j] = ALIVE;
                }
            }
        }
    }
}

// Print the game board
void print_board(game_board_t *board) {
    // Print the board header
    printf("+");
    for (int i = 0; i < SIZE; i++) {
        printf("---");
    }
    printf("+\n");

    // Print the board cells
    for (int i = 0; i < SIZE; i++) {
        printf("|");
        for (int j = 0; j < SIZE; j++) {
            if (board->cells[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    // Print the board footer
    printf("+");
    for (int i = 0; i < SIZE; i++) {
        printf("---");
    }
    printf("+\n");
}