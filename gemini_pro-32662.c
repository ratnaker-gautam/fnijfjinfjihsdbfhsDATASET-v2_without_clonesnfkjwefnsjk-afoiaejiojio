//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE_PIECE 'W'
#define BLACK_PIECE 'B'
#define EMPTY_SQUARE '.'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} game_state;

void initialize_game(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    state->board[i][j] = BLACK_PIECE;
                } else if (i > 4) {
                    state->board[i][j] = WHITE_PIECE;
                } else {
                    state->board[i][j] = EMPTY_SQUARE;
                }
            } else {
                state->board[i][j] = EMPTY_SQUARE;
            }
        }
    }
    state->current_player = WHITE_PIECE;
}

void print_board(game_state *state) {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%c ", 'A' + i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }
    if (state->board[from_row][from_col] == EMPTY_SQUARE) {
        return 0;
    }
    if (state->board[to_row][to_col] != EMPTY_SQUARE) {
        return 0;
    }
    int delta_row = to_row - from_row;
    int delta_col = to_col - from_col;
    if (state->current_player == WHITE_PIECE) {
        if (delta_row == 1 && abs(delta_col) == 1) {
            return 1;
        } else if (delta_row == 2 && abs(delta_col) == 2 && state->board[from_row + 1][from_col + (delta_col / 2)] == BLACK_PIECE) {
            return 1;
        }
    } else if (state->current_player == BLACK_PIECE) {
        if (delta_row == -1 && abs(delta_col) == 1) {
            return 1;
        } else if (delta_row == -2 && abs(delta_col) == 2 && state->board[from_row - 1][from_col + (delta_col / 2)] == WHITE_PIECE) {
            return 1;
        }
    }
    return 0;
}

void make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(state, from_row, from_col, to_row, to_col)) {
        return;
    }
    int delta_row = to_row - from_row;
    int delta_col = to_col - from_col;
    state->board[to_row][to_col] = state->board[from_row][from_col];
    state->board[from_row][from_col] = EMPTY_SQUARE;
    if (abs(delta_row) == 2) {
        state->board[from_row + (delta_row / 2)][from_col + (delta_col / 2)] = EMPTY_SQUARE;
    }
    if (to_row == 0 || to_row == BOARD_SIZE - 1) {
        state->board[to_row][to_col] = (state->current_player == WHITE_PIECE) ? 'Q' : 'q';
    }
    state->current_player = (state->current_player == WHITE_PIECE) ? BLACK_PIECE : WHITE_PIECE;
}

int is_game_over(game_state *state) {
    int white_count = 0;
    int black_count = 0;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (state->board[i][j] == WHITE_PIECE || state->board[i][j] == 'Q') {
                ++white_count;
            } else if (state->board[i][j] == BLACK_PIECE || state->board[i][j] == 'q') {
                ++black_count;
            }
        }
    }
    if (white_count == 0 || black_count == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game_state state;
    initialize_game(&state);
    print_board(&state);
    while (!is_game_over(&state)) {
        char from_square[3];
        char to_square[3];
        printf("Enter your move (%s to move): ", (state.current_player == WHITE_PIECE) ? "White" : "Black");
        scanf("%s %s", from_square, to_square);
        int from_row = from_square[1] - '1';
        int from_col = from_square[0] - 'A';
        int to_row = to_square[1] - '1';
        int to_col = to_square[0] - 'A';
        make_move(&state, from_row, from_col, to_row, to_col);
        print_board(&state);
    }
    if (state.current_player == WHITE_PIECE) {
        printf("Black wins!");
    } else {
        printf("White wins!");
    }
    return 0;
}