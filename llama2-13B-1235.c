//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    int alive[WIDTH][HEIGHT];
} game_board;

// Function to initialize the game board
void init_board(game_board *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board->alive[i][j] = rand() % 2;
        }
    }
}

// Function to draw the game board
void draw_board(game_board *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->alive[i][j]) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the game board
void update_board(game_board *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (board->alive[i][j]) {
                if (board->alive[i][j - 1] && board->alive[i][j + 1] && board->alive[i][j + 2]) {
                    // Cell is alive and has three alive neighbors, leave it alive
                    board->alive[i][j] = 1;
                } else if (board->alive[i][j - 1] && board->alive[i][j + 1]) {
                    // Cell is alive and has two alive neighbors, leave it alive
                    board->alive[i][j] = 1;
                } else {
                    // Cell is alive but has no alive neighbors, set it to dead
                    board->alive[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    game_board board;

    init_board(&board);
    draw_board(&board);

    for (int i = 0; i < 100; i++) {
        update_board(&board);
        draw_board(&board);
    }

    return 0;
}