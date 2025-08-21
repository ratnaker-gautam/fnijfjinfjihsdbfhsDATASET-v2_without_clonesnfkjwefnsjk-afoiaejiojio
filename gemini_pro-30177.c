//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BLACK 'B'
#define WHITE 'W'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char turn;
    int black_pieces;
    int white_pieces;
} game_state;

void init_board(game_state *state) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    state->board[i][j] = BLACK;
                } else if (i > 4) {
                    state->board[i][j] = WHITE;
                } else {
                    state->board[i][j] = EMPTY;
                }
            } else {
                state->board[i][j] = EMPTY;
            }
        }
    }
    state->turn = BLACK;
    state->black_pieces = 12;
    state->white_pieces = 12;
}

void print_board(game_state *state) {
    int i, j;
    printf("  ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
    printf("Black pieces: %d\n", state->black_pieces);
    printf("White pieces: %d\n", state->white_pieces);
    printf("Turn: %c\n", state->turn);
}

int is_valid_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    char piece = state->board[from_row][from_col];
    char opponent_piece = state->turn == BLACK ? WHITE : BLACK;
    int diff_row = to_row - from_row;
    int diff_col = to_col - from_col;
    int abs_diff_row = abs(diff_row);
    int abs_diff_col = abs(diff_col);

    // Check if the piece is the correct color.
    if (piece != state->turn) {
        return 0;
    }

    // Check if the move is diagonal.
    if (abs_diff_row != abs_diff_col) {
        return 0;
    }

    // Check if the move is one square forward.
    if (state->turn == BLACK) {
        if (diff_row != -1) {
            return 0;
        }
    } else {
        if (diff_row != 1) {
            return 0;
        }
    }

    // Check if the move is a capture.
    if (abs_diff_row == 2) {
        if (state->board[(from_row + to_row) / 2][(from_col + to_col) / 2] != opponent_piece) {
            return 0;
        }
    }

    // Check if the move is to an empty square.
    if (state->board[to_row][to_col] != EMPTY) {
        return 0;
    }

    return 1;
}

void make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    char piece = state->board[from_row][from_col];
    char opponent_piece = state->turn == BLACK ? WHITE : BLACK;
    int diff_row = to_row - from_row;
    int diff_col = to_col - from_col;

    // Move the piece.
    state->board[to_row][to_col] = piece;
    state->board[from_row][from_col] = EMPTY;

    // Capture the opponent's piece if necessary.
    if (abs(diff_row) == 2) {
        state->board[(from_row + to_row) / 2][(from_col + to_col) / 2] = EMPTY;
        if (state->turn == BLACK) {
            state->white_pieces--;
        } else {
            state->black_pieces--;
        }
    }

    // Check if the piece has become a king.
    if (state->turn == BLACK && to_row == 0) {
        state->board[to_row][to_col] = 'b';
    } else if (state->turn == WHITE && to_row == BOARD_SIZE - 1) {
        state->board[to_row][to_col] = 'w';
    }

    // Change the turn.
    state->turn = opponent_piece;
}

int is_game_over(game_state *state) {
    int i, j;
    int black_pieces = 0;
    int white_pieces = 0;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == BLACK) {
                black_pieces++;
            } else if (state->board[i][j] == WHITE) {
                white_pieces++;
            }
        }
    }
    if (black_pieces == 0 || white_pieces == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game_state state;
    int from_row, from_col, to_row, to_col;
    int game_over = 0;

    init_board(&state);
    print_board(&state);

    while (!game_over) {
        printf("Enter move (e.g. 0 0 1 1): ");
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

        if (is_valid_move(&state, from_row, from_col, to_row, to_col)) {
            make_move(&state, from_row, from_col, to_row, to_col);
            print_board(&state);
        } else {
            printf("Invalid move.\n");
        }

        game_over = is_game_over(&state);
    }

    if (state.black_pieces == 0) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}