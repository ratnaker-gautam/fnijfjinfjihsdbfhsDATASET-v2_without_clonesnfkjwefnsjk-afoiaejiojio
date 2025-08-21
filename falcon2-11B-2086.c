//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define ROWS 100
#define COLS 100

// Define the state of each cell
typedef enum { ALIVE, DEAD } cell_state;

// Define the board
cell_state board[ROWS][COLS];

// Function to print the board
void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", (board[i][j] == ALIVE)? 'A' : 'D');
        }
        printf("\n");
    }
}

// Function to initialize the board
void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = ALIVE;
        }
    }
}

// Function to run the game of life
void run_game_of_life() {
    int iterations = 10;

    // Initialize the board
    init_board();

    // Print the initial board
    print_board();

    // Run the game of life
    for (int i = 0; i < iterations; i++) {
        int next_state[ROWS][COLS];

        // Count the number of live neighbors
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                int live_neighbors = 0;
                if (i > 0) {
                    live_neighbors += (board[i - 1][j] == ALIVE);
                }
                if (i < ROWS - 1) {
                    live_neighbors += (board[i + 1][j] == ALIVE);
                }
                if (j > 0) {
                    live_neighbors += (board[i][j - 1] == ALIVE);
                }
                if (j < COLS - 1) {
                    live_neighbors += (board[i][j + 1] == ALIVE);
                }

                // Update the state of the cell
                if (board[i][j] == ALIVE && (live_neighbors < 2 || live_neighbors > 3)) {
                    next_state[i][j] = DEAD;
                } else if (board[i][j] == DEAD && live_neighbors == 3) {
                    next_state[i][j] = ALIVE;
                }
            }
        }

        // Update the board
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = next_state[i][j];
            }
        }

        // Print the next board
        printf("\n");
        print_board();
    }
}

int main() {
    srand(time(0));
    init_board();
    run_game_of_life();
    return 0;
}