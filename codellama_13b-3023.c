//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: mind-bending
// Game of Life in a mind-bending style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Array to store the current state of the game
int board[HEIGHT][WIDTH];

// Function to print the current state of the game
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("x");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the state of the game
void update_board() {
    // Iterate over each cell
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                        alive_neighbors += board[i + k][j + l];
                    }
                }
            }
            // Apply the rules of the game
            if (board[i][j] == 1 && alive_neighbors < 2) {
                board[i][j] = 0;
            } else if (board[i][j] == 1 && alive_neighbors > 3) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && alive_neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    // Initialize the board with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial state of the board
    print_board();

    // Update the state of the board 10 times
    for (int i = 0; i < 10; i++) {
        update_board();
        print_board();
    }

    return 0;
}