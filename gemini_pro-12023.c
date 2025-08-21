//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <assert.h>

#define BOARD_WIDTH 10  // Sherlock Holmes would never use an even number
#define BOARD_HEIGHT 10

// The game of life board
bool board[BOARD_HEIGHT][BOARD_WIDTH];

// Count the number of living neighbors of a cell at (x, y)
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }
            // Wrap around the edges of the board
            int nx = (x + i + BOARD_WIDTH) % BOARD_WIDTH;
            int ny = (y + j + BOARD_HEIGHT) % BOARD_HEIGHT;
            // Increment the count if the neighbor is alive
            count += board[ny][nx];
        }
    }
    return count;
}

// Update the board according to the game of life rules
void update_board() {
    // Create a temporary board to store the next generation
    bool next_board[BOARD_HEIGHT][BOARD_WIDTH];
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(i, j);
            // Apply the game of life rules
            if (board[i][j]) {
                next_board[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                next_board[i][j] = (neighbors == 3);
            }
        }
    }
    // Copy the temporary board to the real board
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

// Display the board
void print_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j] ? '*' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

// Main game loop
int main() {
    // Initialize the board with a random pattern
    srand(time(NULL));
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Play the game of life for 100 generations
    for (int i = 0; i < 100; i++) {
        // Print the board
        printf("Generation %d:\n", i + 1);
        print_board();

        // Update the board
        update_board();
    }

    return 0;
}