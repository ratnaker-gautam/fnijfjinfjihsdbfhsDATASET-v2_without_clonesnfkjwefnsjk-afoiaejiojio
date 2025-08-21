//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#define BOARD_WIDTH  80
#define BOARD_HEIGHT 25
#define MAX_GENERATIONS 100

// A cell on the game board.
typedef struct {
    bool is_alive;
    int neighbour_count;
} cell_t;

// The game board.
static cell_t board[BOARD_WIDTH][BOARD_HEIGHT];

// Initialize the game board with random values.
static void init_board(void) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].is_alive = rand() % 2;
            board[i][j].neighbour_count = 0;
        }
    }
}

// Count the number of living neighbours for a given cell.
static int count_neighbours(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < BOARD_WIDTH && j >= 0 && j < BOARD_HEIGHT &&
                !(i == x && j == y) && board[i][j].is_alive) {
                count++;
            }
        }
    }
    return count;
}

// Update the game board to the next generation.
static void update_board(void) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].neighbour_count = count_neighbours(i, j);
            if (board[i][j].is_alive) {
                if (board[i][j].neighbour_count < 2 || board[i][j].neighbour_count > 3) {
                    board[i][j].is_alive = false;
                }
            } else {
                if (board[i][j].neighbour_count == 3) {
                    board[i][j].is_alive = true;
                }
            }
        }
    }
}

// Print the game board to the console.
static void print_board(void) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%c", board[i][j].is_alive ? '#' : '.');
        }
        printf("\n");
    }
}

// Main function.
int main(void) {
    init_board();

    for (int i = 0; i < MAX_GENERATIONS; i++) {
        print_board();
        update_board();
        printf("\n");
    }

    return 0;
}