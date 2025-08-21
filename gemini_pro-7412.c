//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
int board[HEIGHT][WIDTH];

// The next generation of the game board
int next[HEIGHT][WIDTH];

// Initialize the game board
void init_board()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

// Print the game board
void print_board()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? 'X' : ' ');
        }
        printf("\n");
    }
}

// Update the game board to the next generation
void update_board()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int x = (i + k + HEIGHT) % HEIGHT;
                    int y = (j + l + WIDTH) % WIDTH;
                    neighbors += board[x][y];
                }
            }

            // Apply the rules of the game of life
            if (board[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    next[i][j] = 0;
                } else {
                    next[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    next[i][j] = 1;
                } else {
                    next[i][j] = 0;
                }
            }
        }
    }

    // Copy the next generation of the game board to the current generation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next[i][j];
        }
    }
}

// Main game loop
int main()
{
    // Initialize the game board
    init_board();

    // Set the initial conditions
    board[10][10] = 1;
    board[10][11] = 1;
    board[10][12] = 1;

    // Run the game loop
    while (1) {
        // Print the game board
        print_board();

        // Update the game board to the next generation
        update_board();

        // Sleep for a bit
        sleep(1);
    }

    return 0;
}