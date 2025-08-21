//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Structure to store the game board
typedef struct {
    char board[ROWS][COLS];
    int score;
} game_t;

// Function to generate a random board
void init_board(game_t *game) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            game->board[i][j] = 'X';
        }
    }
    game->score = 0;
}

// Function to check if a cell is empty
int is_empty(game_t *game, int row, int col) {
    return game->board[row][col] == ' ';
}

// Function to place a 'O' or 'X' in a cell
void place_mark(game_t *game, int row, int col, char mark) {
    game->board[row][col] = mark;
    game->score++;
}

// Function to check if a row, column, or diagonal is full
int is_full(game_t *game, int row, int col) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (game->board[i][j] == ' ') continue;
            if (i == row && j == col) return 0;
        }
    }
    return 1;
}

// Function to check if the game is over
int is_game_over(game_t *game) {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (is_empty(game, row, col)) break;
        }
        if (col == COLS) return 1;
    }
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (is_empty(game, row, col)) break;
        }
        if (row == ROWS) return 1;
    }
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (is_empty(game, row, col)) break;
        }
        if (is_full(game, row, col)) return 1;
    }
    return 0;
}

// Main game loop
int main() {
    srand(time(NULL));
    game_t game;
    init_board(&game);

    while (!is_game_over(&game)) {
        int row, col;
        char mark;

        // Get the user's input
        printf("Enter a row (1-%d), column (1-%d), or 'q' to quit: ", ROWS, COLS);
        scanf("%d%c", &row, &mark);

        // Place the mark in the board
        place_mark(&game, row, col, mark);

        // Check if the game is over
        if (is_game_over(&game)) break;
    }

    printf("Game over! Score: %d\n", game.score);
    return 0;
}