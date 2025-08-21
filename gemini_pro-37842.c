//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 25
#define GENERATIONS 500

// Cell states
#define DEAD 0
#define ALIVE 1

// Game board
int board[HEIGHT][WIDTH];

// Initialize the game board with random cells
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && board[i][j] == ALIVE) {
                count++;
            }
        }
    }
    if (board[x][y] == ALIVE) {
        count--;
    }
    return count;
}

// Update the game board according to the rules of Conway's Game of Life
void update_board() {
    int new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            }
        }
    }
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
            printf("%c", board[i][j] == ALIVE ? '#' : ' ');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Run the game for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the game board
        update_board();

        // Print the game board to the console
        print_board();

        // Delay for a short time to slow down the animation
        usleep(100000);
    }

    return 0;
}