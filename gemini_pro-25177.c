//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} point;

int main() {
    // Create the game board
    char board[HEIGHT][WIDTH];
    memset(board, ' ', sizeof(board));

    // Initialize the game board with some random cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = '*';
            }
        }
    }

    // Create a list of points that represent the cells that are alive
    point cells[WIDTH * HEIGHT];
    int num_cells = 0;

    // Find all of the cells that are alive
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == '*') {
                cells[num_cells].x = j;
                cells[num_cells].y = i;
                num_cells++;
            }
        }
    }

    // Run the game for a number of generations
    int generations = 100;
    for (int g = 0; g < generations; g++) {
        // Create a new game board
        char new_board[HEIGHT][WIDTH];
        memset(new_board, ' ', sizeof(new_board));

        // Copy the living cells from the old board to the new board
        for (int i = 0; i < num_cells; i++) {
            new_board[cells[i].y][cells[i].x] = '*';
        }

        // Update the game board based on the rules of the Game of Life
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                // Get the number of living neighbors
                int num_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) {
                            continue;
                        }
                        if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                            if (new_board[i + k][j + l] == '*') {
                                num_neighbors++;
                            }
                        }
                    }
                }

                // Apply the rules of the Game of Life
                if (new_board[i][j] == ' ' && num_neighbors == 3) {
                    new_board[i][j] = '*';
                } else if (new_board[i][j] == '*' && (num_neighbors < 2 || num_neighbors > 3)) {
                    new_board[i][j] = ' ';
                }
            }
        }

        // Copy the new game board to the old game board
        memcpy(board, new_board, sizeof(board));

        // Find all of the cells that are alive
        num_cells = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (board[i][j] == '*') {
                    cells[num_cells].x = j;
                    cells[num_cells].y = i;
                    num_cells++;
                }
            }
        }

        // Print the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}