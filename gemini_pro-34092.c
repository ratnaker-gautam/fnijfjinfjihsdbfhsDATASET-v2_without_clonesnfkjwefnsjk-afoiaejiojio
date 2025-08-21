//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board dimensions
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
int board[HEIGHT][WIDTH];

// Initialize the game board with random cell states
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the game board to the console
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;

    // Check the eight neighboring cells
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the neighboring cell is within the board bounds
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                // Count the living neighbor
                if (board[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }

    return count;
}

// Update the game board to the next generation
void update_board() {
    // Create a temporary board to hold the next generation
    int next_board[HEIGHT][WIDTH];

    // Iterate over each cell in the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(i, j);

            // Apply the rules of the Game of Life
            if (board[i][j] == ALIVE) {
                // A living cell with 2 or 3 living neighbors survives
                if (neighbors == 2 || neighbors == 3) {
                    next_board[i][j] = ALIVE;
                } else {
                    // Otherwise, the cell dies
                    next_board[i][j] = DEAD;
                }
            } else {
                // A dead cell with exactly 3 living neighbors is born
                if (neighbors == 3) {
                    next_board[i][j] = ALIVE;
                } else {
                    // Otherwise, the cell remains dead
                    next_board[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the next generation board to the original board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

// Run the Game of Life simulation
void run_simulation() {
    // Initialize the game board
    init_board();

    // Print the initial game board
    print_board();

    // Update the game board for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the game board to the next generation
        update_board();

        // Print the current generation
        print_board();
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the Game of Life simulation
    run_simulation();

    return 0;
}