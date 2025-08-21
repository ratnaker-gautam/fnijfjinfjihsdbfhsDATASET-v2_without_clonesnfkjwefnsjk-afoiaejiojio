//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game board
typedef struct {
    int alive;   // Whether the cell is alive or not
    int next;   // The next state of the cell (dead or alive)
} Cell;

// Function to initialize the game board
void init_board(Cell board[]) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board[i * HEIGHT + j].alive = (i % 2 == 0) && (j % 2 == 0);
            board[i * HEIGHT + j].next = board[i * HEIGHT + j].alive;
        }
    }
}

// Function to update the game board
void update_board(Cell board[]) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (board[i * HEIGHT + j].alive && (board[i * HEIGHT + j].next == 1 || board[i * HEIGHT + j].next == 3)) {
                board[i * HEIGHT + j].next = 1;
            }
            // If the cell is alive and has fewer than two alive neighbors, kill it
            else if (board[i * HEIGHT + j].alive && board[i * HEIGHT + j].next == 2) {
                board[i * HEIGHT + j].next = 0;
            }
            // If the cell is dead and has exactly three alive neighbors, bring it to life
            else if (board[i * HEIGHT + j].next == 0 && board[i * HEIGHT + j].alive == 0 && (board[i * HEIGHT + j].alive == 1 && board[i * HEIGHT + j + 1].alive == 1 && board[i * HEIGHT + j + 1].alive == 1 && board[i * HEIGHT + j + 2].alive == 1)) {
                board[i * HEIGHT + j].next = 1;
            }
            // Otherwise, leave the cell alone
            else {
                board[i * HEIGHT + j].next = board[i * HEIGHT + j].alive;
            }
        }
    }
}

// Function to draw the game board
void draw_board(Cell board[]) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board[i * HEIGHT + j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    Cell board[WIDTH * HEIGHT];

    init_board(board);

    for (int i = 0; i < 100; i++) {
        update_board(board);
        draw_board(board);
    }

    return 0;
}