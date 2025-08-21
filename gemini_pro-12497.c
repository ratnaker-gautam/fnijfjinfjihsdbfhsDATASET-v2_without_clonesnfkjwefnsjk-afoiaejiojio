//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Probability of a cell being alive at the start
#define ALIVE_PROBABILITY 0.5

// Number of generations to simulate
#define GENERATIONS 100

// The game board
char board[HEIGHT][WIDTH];

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Randomly set the cell to alive or dead
            board[i][j] = (rand() % 100) < (ALIVE_PROBABILITY * 100) ? 'X' : ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;

    // Check the 8 cells around the given cell
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the neighbor is alive
            if (board[x + i][y + j] == 'X') {
                count++;
            }
        }
    }

    return count;
}

// Function to update the game board to the next generation
void update_board() {
    // Create a temporary board to store the next generation
    char next_board[HEIGHT][WIDTH];

    // Iterate over each cell in the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(i, j);

            // Apply the rules of the Game of Life
            if (board[i][j] == 'X') {
                // A living cell with 2 or 3 living neighbors survives
                if (neighbors == 2 || neighbors == 3) {
                    next_board[i][j] = 'X';
                } else {
                    // Otherwise, the cell dies
                    next_board[i][j] = ' ';
                }
            } else {
                // A dead cell with exactly 3 living neighbors is born
                if (neighbors == 3) {
                    next_board[i][j] = 'X';
                } else {
                    // Otherwise, the cell remains dead
                    next_board[i][j] = ' ';
                }
            }
        }
    }

    // Copy the temporary board to the game board
    memcpy(board, next_board, sizeof(board));
}

int main() {
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Print the initial board
    print_board();

    // Simulate the game of life for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the board to the next generation
        update_board();

        // Print the updated board
        print_board();

        // Pause for a short time to allow the user to see the changes
        //usleep(100000);
    }

    return 0;
}