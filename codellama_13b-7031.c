//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: statistical
/*
 * game_of_life.c
 *
 * A game of life implementation in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 32
#define COLS 32

// Cell states
#define ALIVE 1
#define DEAD 0

// Game of life rules
#define RULE_1 1 // Any live cell with fewer than two live neighbors dies
#define RULE_2 2 // Any live cell with two or three live neighbors lives
#define RULE_3 3 // Any live cell with more than three live neighbors dies
#define RULE_4 4 // Any dead cell with exactly three live neighbors becomes a live cell

// Game of life board
int board[ROWS][COLS] = { 0 };

// Initialize the board with a random pattern
void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the board
void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of live neighbors for a given cell
int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int neighbor_row = (row + i + ROWS) % ROWS;
            int neighbor_col = (col + j + COLS) % COLS;
            if (board[neighbor_row][neighbor_col] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the board according to the game of life rules
void update_board() {
    int next_board[ROWS][COLS] = { 0 };
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbor_count = count_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                if (neighbor_count < RULE_1) {
                    next_board[i][j] = DEAD;
                } else if (neighbor_count <= RULE_2) {
                    next_board[i][j] = ALIVE;
                } else if (neighbor_count > RULE_3) {
                    next_board[i][j] = DEAD;
                }
            } else {
                if (neighbor_count == RULE_4) {
                    next_board[i][j] = ALIVE;
                }
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    print_board();
    for (int i = 0; i < 10; i++) {
        update_board();
        print_board();
    }
    return 0;
}