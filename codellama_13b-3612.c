//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: excited
/*
 * Excited Game of Life
 *
 * This program is a unique example of the Game of Life,
 * where the cells are excited and have a chance to die
 * if they are not excited enough.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define EXCITEMENT 10

// Define the cell structure
struct cell {
    int x;
    int y;
    int excited;
};

// Define the game board
struct board {
    struct cell cells[WIDTH][HEIGHT];
};

// Function to initialize the board
void init_board(struct board *board) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            board->cells[x][y].x = x;
            board->cells[x][y].y = y;
            board->cells[x][y].excited = 0;
        }
    }
}

// Function to print the board
void print_board(struct board *board) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (board->cells[x][y].excited > EXCITEMENT) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to update the board
void update_board(struct board *board) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int neighbors = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) {
                        continue;
                    }
                    int nx = x + i;
                    int ny = y + j;
                    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                        neighbors += board->cells[nx][ny].excited;
                    }
                }
            }
            if (neighbors > EXCITEMENT) {
                board->cells[x][y].excited += 1;
            } else {
                board->cells[x][y].excited -= 1;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the board
    struct board board;
    init_board(&board);

    // Print the initial board
    print_board(&board);

    // Update the board
    update_board(&board);

    // Print the updated board
    print_board(&board);

    return 0;
}