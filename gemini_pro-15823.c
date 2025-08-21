//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The size of the game board.
#define BOARD_SIZE 20

// The number of generations to simulate.
#define NUM_GENERATIONS 100

// A cell on the game board.
typedef struct {
    bool is_alive;
} cell_t;

// The game board.
cell_t board[BOARD_SIZE][BOARD_SIZE];

// The number of living neighbors for a given cell.
int num_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int neighbor_x = x + i;
            int neighbor_y = y + j;
            if (neighbor_x < 0 || neighbor_x >= BOARD_SIZE || neighbor_y < 0 || neighbor_y >= BOARD_SIZE) {
                continue;
            }
            if (board[neighbor_x][neighbor_y].is_alive) {
                count++;
            }
        }
    }
    return count;
}

// Update the state of the game board.
void update_board() {
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            int neighbors = num_neighbors(x, y);
            if (board[x][y].is_alive) {
                if (neighbors < 2 || neighbors > 3) {
                    board[x][y].is_alive = false;
                }
            } else {
                if (neighbors == 3) {
                    board[x][y].is_alive = true;
                }
            }
        }
    }
}

// Print the game board to the console.
void print_board() {
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            printf("%c", board[x][y].is_alive ? '*' : ' ');
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game board.
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            board[x][y].is_alive = false;
        }
    }

    // Set up the initial state of the game board.
    board[10][10].is_alive = true;
    board[10][11].is_alive = true;
    board[10][12].is_alive = true;

    // Simulate the game of life for a number of generations.
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_board();
        print_board();
        printf("\n");
    }

    return 0;
}