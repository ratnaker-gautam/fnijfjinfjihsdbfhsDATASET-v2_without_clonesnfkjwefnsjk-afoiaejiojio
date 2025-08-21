//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

// Define the game board
char board[WIDTH][HEIGHT];

// Define the game rules
#define BIRTH_MIN 3
#define BIRTH_MAX 3
#define SURVIVE_MIN 2
#define SURVIVE_MAX 3

// Define the game state
enum {
    DEAD = 0,
    ALIVE = 1
};

// Initialize the game board
void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

// Update the game board
void update_board() {
    // Create a temporary board to store the new state of the game
    char new_board[WIDTH][HEIGHT];

    // Loop through each cell on the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Count the number of live neighbors
            int neighbors = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    // Skip the cell itself
                    if (di == 0 && dj == 0) {
                        continue;
                    }

                    // Check if the neighbor is alive
                    int ni = (i + di + WIDTH) % WIDTH;
                    int nj = (j + dj + HEIGHT) % HEIGHT;
                    if (board[ni][nj] == ALIVE) {
                        neighbors++;
                    }
                }
            }

            // Update the cell state based on the game rules
            if (board[i][j] == DEAD) {
                if (neighbors >= BIRTH_MIN && neighbors <= BIRTH_MAX) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            } else {
                if (neighbors >= SURVIVE_MIN && neighbors <= SURVIVE_MAX) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the new board to the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main game loop
int main() {
    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Update the game board
    while (true) {
        update_board();

        // Print the game board
        print_board();
    }

    return 0;
}