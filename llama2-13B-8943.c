//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Structure to represent a cell in the game board
typedef struct {
    int alive;  // Whether the cell is alive (1) or dead (0)
    int color;  // The color of the cell (red, green, or blue)
} Cell;

// Function to initialize the game board with random values
void init_board(Cell board[][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Set the cell to a random alive state
            board[i][j].alive = (rand() % 2) ? 1 : 0;
            // Set the cell to a random color
            board[i][j].color = (rand() % 3) + 1;
        }
    }
}

// Function to draw the game board
void draw_board(Cell board[][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Draw the cell with the appropriate color
            if (board[i][j].alive) {
                printf(" \033[32m%c\033[0m ", (board[i][j].color == 1) ? 'R' : (board[i][j].color == 2) ? 'G' : 'B');
            } else {
                printf(" \033[30m%c\033[0m ", (board[i][j].color == 1) ? 'R' : (board[i][j].color == 2) ? 'G' : 'B');
            }
        }
        printf("\n");
    }
}

// Function to update the game board
void update_board(Cell board[][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (board[i][j].alive && (board[i][j].alive == board[i][j + 1].alive) && (board[i][j].alive == board[i][j + 2].alive)) {
                board[i][j].alive = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, die
                if (board[i][j].alive) {
                    board[i][j].alive = 0;
                }
            }
            // If the cell is dead and has three alive neighbors, come to life
            if (!board[i][j].alive && (board[i][j + 1].alive) && (board[i][j + 2].alive)) {
                board[i][j].alive = 1;
            }
        }
    }
}

int main() {
    // Initialize the game board
    Cell board[WIDTH][HEIGHT];
    init_board(board);

    // Draw the game board
    draw_board(board);

    // Update the game board for 100 generations
    for (int i = 0; i < 100; i++) {
        update_board(board);
        draw_board(board);
        printf("Generation %d\n", i + 1);
        sleep(1);  // Add a delay between generations
    }

    return 0;
}