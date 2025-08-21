//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

// Define the game board as a 2D array
int board[WIDTH][HEIGHT];

// Function to draw the game board
void draw_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to update the game board
void update_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive
            if (board[i][j] == 1) {
                // If alive, apply the game of life rules
                if (((i + j) % 2) == 0) { // Check if the cell is in the top or bottom row
                    board[i][j] = (board[i][j] == 1) ? 1 : 0; // Keep the cell alive if it's in the top or bottom row
                } else {
                    board[i][j] = (board[i][j] == 1) ? 0 : 1; // Flip the cell if it's not in the top or bottom row
                }
            }
        }
    }
}

int main() {
    // Initialize the game board with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = (rand() % 2) + 1;
        }
    }

    // Draw the game board
    draw_board();

    // Update the game board
    update_board();

    // Draw the game board again
    draw_board();

    return 0;
}