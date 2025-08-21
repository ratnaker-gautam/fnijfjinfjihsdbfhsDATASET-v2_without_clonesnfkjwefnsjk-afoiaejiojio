//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: surrealist
// Surrealist Game of Life in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns
#define ROWS 100
#define COLS 100

// Define the cell state
typedef enum { DEAD, ALIVE } cell_state_t;

// Define the game board
cell_state_t game_board[ROWS][COLS];

// Initialize the game board
void init_game_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            game_board[i][j] = rand() % 2 ? ALIVE : DEAD;
        }
    }
}

// Print the game board
void print_game_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", game_board[i][j]);
        }
        printf("\n");
    }
}

// Calculate the next generation
void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int row = (i + k + ROWS) % ROWS;
                    int col = (j + l + COLS) % COLS;
                    if (game_board[row][col] == ALIVE) {
                        count++;
                    }
                }
            }
            if (game_board[i][j] == ALIVE && (count < 2 || count > 3)) {
                game_board[i][j] = DEAD;
            } else if (game_board[i][j] == DEAD && count == 3) {
                game_board[i][j] = ALIVE;
            }
        }
    }
}

// Main function
int main() {
    init_game_board();
    print_game_board();
    for (int i = 0; i < 100; i++) {
        next_generation();
        print_game_board();
    }
    return 0;
}