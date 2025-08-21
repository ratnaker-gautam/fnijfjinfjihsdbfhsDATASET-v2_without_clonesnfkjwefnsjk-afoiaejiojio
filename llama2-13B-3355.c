//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Declare 2D array to store the game board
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

// Function to apply game of life rules
void apply_rules() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check if cell is alive and has 2 or 3 alive neighbors
            if (board[i][j] == 1 && (board[i][j - 1] + board[i][j + 1] + board[i - 1][j] + board[i + 1][j]) >= 2) {
                board[i][j] = 1; // Cell stays alive
            } else if (board[i][j] == 1 && (board[i][j - 1] + board[i][j + 1] + board[i - 1][j] + board[i + 1][j]) < 2) {
                board[i][j] = 0; // Cell dies
            } else {
                board[i][j] = 0; // Cell stays dead
            }
        }
    }
}

// Function to update the game board
void update_board() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Randomly set cells to alive or dead
            if (rand() % 2) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    // Initialize the game board with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Draw the game board
    draw_board();

    // Update the game board
    update_board();

    // Apply game of life rules
    apply_rules();

    // Draw the updated game board
    draw_board();

    return 0;
}