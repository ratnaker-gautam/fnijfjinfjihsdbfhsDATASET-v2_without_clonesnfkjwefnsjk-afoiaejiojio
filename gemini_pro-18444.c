//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_EMPTY '.'
#define PIECE_BLACK 'b'
#define PIECE_WHITE 'w'
#define PIECE_BLACK_KING 'B'
#define PIECE_WHITE_KING 'W'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for black, 1 for white
} game_state;

void init_game_state(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    state->board[i][j] = PIECE_BLACK;
                } else if (i > 4) {
                    state->board[i][j] = PIECE_WHITE;
                } else {
                    state->board[i][j] = PIECE_EMPTY;
                }
            } else {
                state->board[i][j] = PIECE_EMPTY;
            }
        }
    }

    state->turn = 0;
}

void print_game_state(game_state *state) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    // Check if the move is within the bounds of the board
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }

    // Check if the piece at the from position is the player's turn
    if (state->turn == 0 && state->board[from_row][from_col] != PIECE_BLACK &&
        state->board[from_row][from_col] != PIECE_BLACK_KING) {
        return 0;
    } else if (state->turn == 1 && state->board[from_row][from_col] != PIECE_WHITE &&
               state->board[from_row][from_col] != PIECE_WHITE_KING) {
        return 0;
    }

    // Check if the to position is empty
    if (state->board[to_row][to_col] != PIECE_EMPTY) {
        return 0;
    }

    // Check if the move is a diagonal move
    if (abs(to_row - from_row) != abs(to_col - from_col)) {
        return 0;
    }

    // Check if the piece is a king or if the move is in the forward direction
    if (state->board[from_row][from_col] != PIECE_BLACK_KING && state->board[from_row][from_col] != PIECE_WHITE_KING &&
        (state->turn == 0 && to_row > from_row) || (state->turn == 1 && to_row < from_row)) {
        return 0;
    }

    // Check if there is a piece to jump over
    if (abs(to_row - from_row) == 2) {
        int jump_row = (to_row + from_row) / 2;
        int jump_col = (to_col + from_col) / 2;
        if (state->board[jump_row][jump_col] == PIECE_EMPTY) {
            return 0;
        }
    }

    return 1;
}

void make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    // Move the piece from the from position to the to position
    state->board[to_row][to_col] = state->board[from_row][from_col];
    state->board[from_row][from_col] = PIECE_EMPTY;

    // Check if the piece became a king
    if (state->turn == 0 && to_row == 0) {
        state->board[to_row][to_col] = PIECE_BLACK_KING;
    } else if (state->turn == 1 && to_row == BOARD_SIZE - 1) {
        state->board[to_row][to_col] = PIECE_WHITE_KING;
    }

    // Check if a piece was jumped over
    if (abs(to_row - from_row) == 2) {
        int jump_row = (to_row + from_row) / 2;
        int jump_col = (to_col + from_col) / 2;
        state->board[jump_row][jump_col] = PIECE_EMPTY;
    }

    // Switch the turn
    state->turn = 1 - state->turn;
}

int is_game_over(game_state *state) {
    // Check if there are no more moves for either player
    int has_moves_black = 0;
    int has_moves_white = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (state->board[i][j] == PIECE_BLACK || state->board[i][j] == PIECE_BLACK_KING) {
                    has_moves_black |= is_valid_move(state, i, j, i, j + 1) | is_valid_move(state, i, j, i, j - 1);
                }
                if (state->board[i][j] == PIECE_WHITE || state->board[i][j] == PIECE_WHITE_KING) {
                    has_moves_white |= is_valid_move(state, i, j, i, j + 1) | is_valid_move(state, i, j, i, j - 1);
                }
            }
        }
    }

    if (!has_moves_black && !has_moves_white) {
        return 1;
    }

    return 0;
}

int main() {
    game_state state;
    init_game_state(&state);

    while (!is_game_over(&state)) {
        print_game_state(&state);

        int from_row, from_col, to_row, to_col;
        printf("Enter the move (from row, from col, to row, to col): ");
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

        while (!is_valid_move(&state, from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
            printf("Invalid move. Try again: ");
            scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        }

        make_move(&state, from_row - 1, from_col - 1, to_row - 1, to_col - 1);
    }

    print_game_state(&state);

    if (state.turn == 0) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }

    return 0;
}