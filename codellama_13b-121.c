//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
// A romantic Bingo Simulator in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5

// Define a structure to store the game state
typedef struct {
    int board[NUM_ROWS][NUM_COLS];
    int current_player;
    int game_over;
} game_state_t;

// Initialize the game state
void init_game_state(game_state_t* game_state) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            game_state->board[i][j] = -1;
        }
    }
    game_state->current_player = 0;
    game_state->game_over = 0;
}

// Print the game state
void print_game_state(game_state_t* game_state) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", game_state->board[i][j]);
        }
        printf("\n");
    }
}

// Check if a player has won
int check_win(game_state_t* game_state) {
    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int row_sum = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            row_sum += game_state->board[i][j];
        }
        if (row_sum == 5) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < NUM_COLS; j++) {
        int col_sum = 0;
        for (int i = 0; i < NUM_ROWS; i++) {
            col_sum += game_state->board[i][j];
        }
        if (col_sum == 5) {
            return 1;
        }
    }

    // Check diagonals
    int diag_sum = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        diag_sum += game_state->board[i][i];
    }
    if (diag_sum == 5) {
        return 1;
    }

    diag_sum = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        diag_sum += game_state->board[i][NUM_ROWS - i - 1];
    }
    if (diag_sum == 5) {
        return 1;
    }

    return 0;
}

// Play a round of Bingo
void play_round(game_state_t* game_state) {
    // Draw a number
    int num = rand() % 25;

    // Mark the number on the board
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (game_state->board[i][j] == num) {
                game_state->board[i][j] = game_state->current_player + 1;
            }
        }
    }

    // Check if the player has won
    if (check_win(game_state)) {
        printf("Player %d wins!\n", game_state->current_player);
        game_state->game_over = 1;
    }

    // Increment the current player
    game_state->current_player = (game_state->current_player + 1) % 2;
}

int main() {
    // Initialize the game state
    game_state_t game_state;
    init_game_state(&game_state);

    // Play a round of Bingo
    play_round(&game_state);

    // Print the game state
    print_game_state(&game_state);

    return 0;
}