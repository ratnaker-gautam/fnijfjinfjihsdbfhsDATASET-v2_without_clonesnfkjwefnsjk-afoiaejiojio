//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to run
#define GENERATIONS 100

// Define the character to represent a live cell
#define ALIVE 'O'

// Define the character to represent a dead cell
#define DEAD ' '

// Create a game board
char board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Get the number of live neighbors for a given cell
int get_num_live_neighbors(int x, int y) {
    int num_live_neighbors = 0;

    // Check the cells around the given cell
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the cell is within the bounds of the game board
            if (x + i < 0 || x + i >= HEIGHT || y + j < 0 || y + j >= WIDTH) {
                continue;
            }

            // Check if the cell is alive
            if (board[x + i][y + j] == ALIVE) {
                num_live_neighbors++;
            }
        }
    }

    return num_live_neighbors;
}

// Update the game board for the next generation
void update_board() {
    // Create a temporary game board to store the new generation
    char new_board[HEIGHT][WIDTH];

    // Copy the current game board to the temporary game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            new_board[i][j] = board[i][j];
        }
    }

    // Update each cell according to the rules of the Game of Life
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int num_live_neighbors = get_num_live_neighbors(i, j);

            // If the cell is alive and has 2 or 3 live neighbors, it stays alive
            if (board[i][j] == ALIVE && (num_live_neighbors == 2 || num_live_neighbors == 3)) {
                new_board[i][j] = ALIVE;
            }

            // If the cell is dead and has exactly 3 live neighbors, it becomes alive
            else if (board[i][j] == DEAD && num_live_neighbors == 3) {
                new_board[i][j] = ALIVE;
            }

            // Otherwise, the cell dies
            else {
                new_board[i][j] = DEAD;
            }
        }
    }

    // Copy the new game board to the current game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Run the Game of Life for a given number of generations
void run_game(int num_generations) {
    for (int i = 0; i < num_generations; i++) {
        // Update the game board for the next generation
        update_board();

        // Print the game board
        print_board();

        // Sleep for a short period of time to slow down the game
        usleep(100000);
    }
}

// Main function
int main() {
    // Initialize the game board
    init_board();

    // Randomly place some live cells on the game board
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 10 == 0) {
                board[i][j] = ALIVE;
            }
        }
    }

    // Run the Game of Life for a given number of generations
    run_game(GENERATIONS);

    return 0;
}