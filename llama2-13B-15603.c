//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent the game board
typedef struct {
    int data[WIDTH][HEIGHT];
} game_board;

// Function to initialize the game board
void init_board(game_board *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board->data[i][j] = (rand() % 2) ? 1 : 0;
        }
    }
}

// Function to apply the game of life rules
void apply_rules(game_board *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (board->data[i][j] == 1 && count_alive_neighbors(board, i, j) >= 2 && count_alive_neighbors(board, i, j) <= 3) {
                board->data[i][j] = 1;
            }
            // If the cell is dead and has exactly three alive neighbors, bring it to life
            else if (board->data[i][j] == 0 && count_alive_neighbors(board, i, j) == 3) {
                board->data[i][j] = 1;
            }
            // Otherwise, leave the cell dead
            else {
                board->data[i][j] = 0;
            }
        }
    }
}

// Function to count the number of alive neighbors of a cell
int count_alive_neighbors(game_board *board, int i, int j) {
    int count = 0;
    int x, y;
    for (x = -1; x <= 1; x++) {
        for (y = -1; y <= 1; y++) {
            if (x == 0 && y == 0) continue; // Don't count the current cell
            if (board->data[i + x][j + y] == 1) count++;
        }
    }
    return count;
}

int main() {
    game_board board;
    init_board(&board);
    for (int i = 0; i < 100; i++) {
        apply_rules(&board);
        printf("Generation %d\n", i);
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                printf("%d ", board.data[j][k]);
            }
            printf("\n");
        }
    }
    return 0;
}