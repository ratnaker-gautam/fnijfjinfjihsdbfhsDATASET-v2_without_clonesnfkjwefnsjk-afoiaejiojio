//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Define a struct to represent a "cell" in the game of life
struct cell {
    int alive;   // Whether the cell is alive or not
    int neighbors_alive; // Number of alive neighbors
};

// Define a 2D array to store the game board
struct cell board[WIDTH][HEIGHT];

// Function to draw the game board
void draw_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the game board based on the current state
void update_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Calculate the number of alive neighbors
            int neighbors_alive = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }
                    if (board[i + k][j + l].alive) {
                        neighbors_alive++;
                    }
                }
            }

            // Update the cell's state based on the number of alive neighbors
            if (board[i][j].alive && neighbors_alive < 2 && neighbors_alive > 0) {
                board[i][j].alive = 0;
            } else if (!board[i][j].alive && neighbors_alive >= 2) {
                board[i][j].alive = 1;
            }
        }
    }
}

// Function to run the game of life
void run_game() {
    srand(time(NULL));

    // Initialize the game board with random alive cells
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j].alive = (rand() % 2) == 0;
        }
    }

    // Run the game loop
    for (int i = 0; i < 100; i++) {
        update_board();
        draw_board();
        printf("Generation %d\n", i);
        sleep(1);
    }
}

int main() {
    // Initialize the game board and run the game
    run_game();
    return 0;
}