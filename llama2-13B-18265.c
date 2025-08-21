//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: artistic
// The Great Table Game of Whimsy and Wonder

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10

// Structure to hold the game state
typedef struct {
    int rows[TABLE_ROWS];
    int cols[TABLE_COLS];
    int current_row;
    int current_col;
} game_state;

// Function to initialize the game state
void init_game_state(game_state *state) {
    int i;
    for (i = 0; i < TABLE_ROWS; i++) {
        state->rows[i] = 0;
        state->cols[i] = 0;
    }
    state->current_row = 0;
    state->current_col = 0;
}

// Function to draw the game board
void draw_board(game_state *state) {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (state->rows[i] & (1 << j)) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to handle user input
void handle_input(game_state *state, char input) {
    int row, col;

    // Check for row input
    if (input >= 'A' && input <= 'J') {
        row = input - 'A';
        if (state->rows[row] & (1 << state->current_col)) {
            // Already occupied, do nothing
        } else {
            state->rows[row] |= (1 << state->current_col);
            state->current_row = row;
            state->current_col = state->current_col + (input - 'A');
        }
    }

    // Check for column input
    else if (input >= '1' && input <= '9') {
        col = input - '1';
        if (state->cols[col] & (1 << state->current_row)) {
            // Already occupied, do nothing
        } else {
            state->cols[col] |= (1 << state->current_row);
            state->current_col = col;
            state->current_row = state->current_row + (input - '1');
        }
    }
}

// Function to check for a win
int check_win(game_state *state) {
    int row, col;

    // Check rows
    for (row = 0; row < TABLE_ROWS; row++) {
        if (state->rows[row] == (1 << state->current_col)) {
            return 1;
        }
    }

    // Check columns
    for (col = 0; col < TABLE_COLS; col++) {
        if (state->cols[col] == (1 << state->current_row)) {
            return 1;
        }
    }

    // Check diagonals
    if (state->rows[state->current_row] == (1 << state->current_col) ||
        state->rows[state->current_row - 1] == (1 << state->current_col) ||
        state->rows[state->current_row + 1] == (1 << state->current_col) ||
        state->cols[state->current_col] == (1 << state->current_row)) {
        return 1;
    }

    return 0;
}

int main() {
    game_state state;
    init_game_state(&state);

    while (1) {
        draw_board(&state);
        printf("Enter a row or column (A-J or 1-9): ");
        char input = getchar();
        handle_input(&state, input);

        if (check_win(&state)) {
            printf("You won! Congratulations!\n");
            break;
        }
    }

    return 0;
}