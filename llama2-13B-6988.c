//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Structure to represent the game board
typedef struct {
    int width;
    int height;
    int cells[100][100];
} game_board;

// Function to initialize the game board
void init_board(game_board *board, int width, int height) {
    board->width = width;
    board->height = height;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            board->cells[i][j] = 0; // Initialize all cells to 0
        }
    }
}

// Function to draw the game board
void draw_board(game_board *board) {
    for (int i = 0; i < board->width; i++) {
        for (int j = 0; j < board->height; j++) {
            if (board->cells[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to apply the game of life rules
void apply_rules(game_board *board) {
    for (int i = 0; i < board->width; i++) {
        for (int j = 0; j < board->height; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || i + k < 0 || j + l < 0 || board->cells[i + k][j + l] == 0) {
                        continue;
                    }
                    alive_neighbors++;
                }
            }

            // Apply the rules
            if (board->cells[i][j] == 1 && alive_neighbors < 2 && alive_neighbors > 0) {
                board->cells[i][j] = 0; // If alive and has less than 2 alive neighbors, die
            } else if (board->cells[i][j] == 0 && alive_neighbors >= 2) {
                board->cells[i][j] = 1; // If dead and has exactly 2 alive neighbors, come to life
            }
        }
    }
}

// Main function
int main() {
    game_board board;
    init_board(&board, 10, 10);

    for (int i = 0; i < 100; i++) {
        draw_board(&board);
        apply_rules(&board);
    }

    return 0;
}