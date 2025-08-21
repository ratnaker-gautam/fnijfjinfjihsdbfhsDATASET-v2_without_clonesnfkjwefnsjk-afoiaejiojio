//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define BOARD_WIDTH (CELL_SIZE * 10)
#define BOARD_HEIGHT (CELL_SIZE * 20)

// Structure to represent a cell in the game board
typedef struct cell {
    int alive;    // Whether the cell is alive or not
    int score;   // The score of the cell (0 for alive, -1 for dead)
} cell_t;

// Array to store the game board
cell_t board[BOARD_WIDTH][BOARD_HEIGHT];

// Function to initialize the game board with random values
void init_board() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].alive = (rand() % 2) ? 1 : 0;
            board[i][j].score = board[i][j].alive ? 0 : -1;
        }
    }
}

// Function to update the game board based on the rules of the Game of Life
void update_board() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (board[i][j].alive && (board[i][j - 1].alive && board[i][j + 1].alive && board[i][j - CELL_SIZE].alive)) {
                // If so, increment the score of the cell
                board[i][j].score++;
            } else if (board[i][j].alive) {
                // If the cell is alive but has no alive neighbors, set its score to -1
                board[i][j].score = -1;
            }
            // Set the cell's alive status based on its score
            board[i][j].alive = (board[i][j].score > 0);
        }
    }
}

// Function to display the game board
void display_board() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%d ", board[i][j].alive);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game board
    init_board();

    // Game loop
    for (int i = 0; i < 100; i++) {
        update_board();
        display_board();
        printf("Score: %d\n", sum_scores());
        sleep(1);
    }

    return 0;
}

// Function to sum the scores of all the cells in the game board
int sum_scores() {
    int score = 0;
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            score += board[i][j].score;
        }
    }
    return score;
}