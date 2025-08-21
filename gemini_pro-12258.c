//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 25

// Define the cell states
typedef enum {
    DEAD,
    ALIVE
} cell_state;

// Create the game board
cell_state board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Get the number of living neighbors for a given cell
int get_neighbors(int x, int y) {
    int count = 0;

    // Check the 8 surrounding cells
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Skip the cell itself
            if (i == x && j == y) {
                continue;
            }

            // Wrap around the edges of the board
            int wrap_i = (i + HEIGHT) % HEIGHT;
            int wrap_j = (j + WIDTH) % WIDTH;

            // Count the living neighbors
            if (board[wrap_i][wrap_j] == ALIVE) {
                count++;
            }
        }
    }

    return count;
}

// Update the game board based on the rules of Conway's Game of Life
void update_board() {
    // Create a temporary board to store the new cell states
    cell_state new_board[HEIGHT][WIDTH];

    // Iterate over each cell in the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Get the number of living neighbors for the cell
            int neighbors = get_neighbors(i, j);

            // Apply the rules of Conway's Game of Life
            if (board[i][j] == ALIVE) {
                // A live cell with fewer than 2 neighbors dies of isolation.
                // A live cell with 2 or 3 neighbors survives.
                // A live cell with more than 3 neighbors dies of overcrowding.
                if (neighbors < 2 || neighbors > 3) {
                    new_board[i][j] = DEAD;
                } else {
                    new_board[i][j] = ALIVE;
                }
            } else {
                // A dead cell with exactly 3 neighbors comes to life.
                if (neighbors == 3) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the new board to the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Print the game board to the console
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] == ALIVE ? '#' : '.');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the game board
    init_board();

    // Set up the initial pattern
    board[10][10] = ALIVE;
    board[10][11] = ALIVE;
    board[10][12] = ALIVE;
    board[11][11] = ALIVE;

    // Run the game loop
    for (int i = 0; i < 100; i++) {
        // Update the game board
        update_board();

        // Print the game board
        print_board();

        printf("\n");
    }

    return 0;
}