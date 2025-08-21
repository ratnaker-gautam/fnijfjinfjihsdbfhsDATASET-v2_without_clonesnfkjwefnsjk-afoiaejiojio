//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define WIDTH 80
#define HEIGHT 25

// Game of Life rules
#define BIRTH_THRESHOLD 3
#define SURVIVAL_THRESHOLD 2

// Cell states
#define DEAD 0
#define ALIVE 1

// Function to create a random game board
void create_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the game board
void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

// Function to count the number of living neighbors of a cell
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y) && board[i][j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the game board according to the Game of Life rules
void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                new_board[i][j] = (neighbors == SURVIVAL_THRESHOLD || neighbors == BIRTH_THRESHOLD) ? ALIVE : DEAD;
            } else {
                new_board[i][j] = (neighbors == BIRTH_THRESHOLD) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a game board
    int board[HEIGHT][WIDTH];
    create_board(board);

    // Print the initial game board
    print_board(board);

    // Run the game loop
    while (1) {
        // Update the game board
        update_board(board);

        // Print the updated game board
        print_board(board);

        // Sleep for a short time to slow down the game
        usleep(100000);
    }

    return 0;
}