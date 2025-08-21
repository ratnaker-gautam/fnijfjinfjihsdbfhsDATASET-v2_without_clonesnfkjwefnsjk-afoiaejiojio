//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define FRAMES 100

// The game board.
int board[WIDTH][HEIGHT];

// The number of living cells in the board.
int alive;

// Initialize the game board.
void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = 0;
        }
    }
    alive = 0;
}

// Print the game board.
void print_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
}

// Update the game board.
void update_board() {
    int new_board[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        count += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j]) {
                new_board[i][j] = (count == 2 || count == 3);
            } else {
                new_board[i][j] = (count == 3);
            }
        }
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the game board.
    init_board();

    // Populate the game board with random cells.
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (rand() % 100 < 50) {
                board[i][j] = 1;
                alive++;
            }
        }
    }

    // Print the game board.
    print_board();

    // Update the game board.
    for (int i = 0; i < FRAMES; i++) {
        update_board();

        // Print the game board.
        print_board();

        // Wait for a key press.
        getchar();
    }

    return 0;
}