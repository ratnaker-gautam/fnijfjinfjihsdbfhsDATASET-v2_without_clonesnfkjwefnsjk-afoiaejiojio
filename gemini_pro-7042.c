//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define BLACK 'B'
#define WHITE 'W'
#define EMPTY '.'

typedef struct {
    char board[SIZE][SIZE];
    char turn;
    int black_pieces;
    int white_pieces;
} game_state;

void print_board(game_state *state) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

void init_board(game_state *state) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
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

int is_valid_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= SIZE || from_col < 0 || from_col >= SIZE) {
        return 0;
    }
    if (to_row < 0 || to_row >= SIZE || to_col < 0 || to_col >= SIZE) {
        return 0;
    }
    if (state->board[from_row][from_col] == EMPTY) {
        return 0;
    }
    if (state->board[to_row][to_col] != EMPTY) {
        return 0;
    }
    if (state->turn == BLACK) {
        if (state->board[from_row][from_col] != BLACK) {
            return 0;
        }
        if (to_row < from_row) {
            return 0;
        }
        if (abs(to_row - from_row) > 2 || abs(to_col - from_col) > 2) {
            return 0;
        }
        if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
            if (state->board[(from_row + to_row) / 2][(from_col + to_col) / 2] != WHITE) {
                return 0;
            }
        }
    } else {
        if (state->board[from_row][from_col] != WHITE) {
            return 0;
        }
        if (to_row > from_row) {
            return 0;
        }
        if (abs(to_row - from_row) > 2 || abs(to_col - from_col) > 2) {
            return 0;
        }
        if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
            if (state->board[(from_row + to_row) / 2][(from_col + to_col) / 2] != BLACK) {
                return 0;
            }
        }
    }
    return 1;
}

void make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    state->board[to_row][to_col] = state->board[from_row][from_col];
    state->board[from_row][from_col] = EMPTY;
    if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
        state->board[(from_row + to_row) / 2][(from_col + to_col) / 2] = EMPTY;
        if (state->turn == BLACK) {
            state->white_pieces--;
        } else {
            state->black_pieces--;
        }
    }
    if (to_row == 0 && state->board[to_row][to_col] == BLACK) {
        state->board[to_row][to_col] = 'Q';
    }
    if (to_row == SIZE - 1 && state->board[to_row][to_col] == WHITE) {
        state->board[to_row][to_col] = 'Q';
    }
    state->turn = (state->turn == BLACK) ? WHITE : BLACK;
}

int is_game_over(game_state *state) {
    if (state->black_pieces == 0 || state->white_pieces == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game_state state;
    init_board(&state);
    print_board(&state);
    while (!is_game_over(&state)) {
        int from_row, from_col, to_row, to_col;
        printf("Enter move for %c (from row, from col, to row, to col): ", state.turn);
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        if (is_valid_move(&state, from_row, from_col, to_row, to_col)) {
            make_move(&state, from_row, from_col, to_row, to_col);
            print_board(&state);
        } else {
            printf("Invalid move!\n");
        }
    }
    if (state.black_pieces == 0) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }
    return 0;
}