//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the size of the board
#define BOARD_WIDTH  80
#define BOARD_HEIGHT 25

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Define the character to represent a live cell
#define LIVE_CELL '*'

// Define the character to represent a dead cell
#define DEAD_CELL ' '

// Define the data type for the board
typedef char board[BOARD_HEIGHT][BOARD_WIDTH];

// Create a new board
void create_board(board b) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            b[i][j] = DEAD_CELL;
        }
    }
}

// Randomize the board
void randomize_board(board b) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (rand() % 2 == 0) {
                b[i][j] = LIVE_CELL;
            }
        }
    }
}

// Print the board to the console
void print_board(board b) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", b[i][j]);
        }
        printf("\n");
    }
}

// Count the number of live neighbors of a cell
int count_neighbors(board b, int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < BOARD_HEIGHT && j >= 0 && j < BOARD_WIDTH) {
                if (b[i][j] == LIVE_CELL) {
                    count++;
                }
            }
        }
    }
    if (b[x][y] == LIVE_CELL) {
        count--;
    }
    return count;
}

// Update the board to the next generation
void update_board(board b) {
    board new_board;
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            int neighbors = count_neighbors(b, i, j);
            if (b[i][j] == LIVE_CELL) {
                if (neighbors == 2 || neighbors == 3) {
                    new_board[i][j] = LIVE_CELL;
                } else {
                    new_board[i][j] = DEAD_CELL;
                }
            } else {
                if (neighbors == 3) {
                    new_board[i][j] = LIVE_CELL;
                } else {
                    new_board[i][j] = DEAD_CELL;
                }
            }
        }
    }
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            b[i][j] = new_board[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new board
    board b;

    // Randomize the board
    randomize_board(b);

    // Print the board to the console
    print_board(b);

    // Update the board to the next generation
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_board(b);

        // Print the board to the console
        print_board(b);

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}