//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PLAYER_1 'X'
#define PLAYER_2 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
    int game_over;
} game_state;

void init_game(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    state->board[i][j] = PLAYER_1;
                } else if (i > 4) {
                    state->board[i][j] = PLAYER_2;
                } else {
                    state->board[i][j] = EMPTY;
                }
            } else {
                state->board[i][j] = EMPTY;
            }
        }
    }
    state->current_player = PLAYER_1;
    state->game_over = 0;
}

void print_board(game_state *state) {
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
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE) {
        return 0;
    }
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }
    if (state->board[from_row][from_col] == EMPTY) {
        return 0;
    }
    if (state->board[to_row][to_col] != EMPTY) {
        return 0;
    }
    if (state->current_player == PLAYER_1) {
        if (to_row - from_row != 1) {
            return 0;
        }
        if (to_col - from_col != 1 && to_col - from_col != -1) {
            return 0;
        }
    } else {
        if (to_row - from_row != -1) {
            return 0;
        }
        if (to_col - from_col != 1 && to_col - from_col != -1) {
            return 0;
        }
    }
    return 1;
}

int is_jump_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(state, from_row, from_col, to_row, to_col)) {
        return 0;
    }
    if (abs(to_row - from_row) != 2) {
        return 0;
    }
    int mid_row = (from_row + to_row) / 2;
    int mid_col = (from_col + to_col) / 2;
    return state->board[mid_row][mid_col] != EMPTY;
}

void make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(state, from_row, from_col, to_row, to_col)) {
        return;
    }
    state->board[to_row][to_col] = state->board[from_row][from_col];
    state->board[from_row][from_col] = EMPTY;
    if (is_jump_move(state, from_row, from_col, to_row, to_col)) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        state->board[mid_row][mid_col] = EMPTY;
    }
    if (state->current_player == PLAYER_1) {
        if (to_row == 0) {
            state->board[to_row][to_col] = PLAYER_2;
        }
    } else {
        if (to_row == BOARD_SIZE - 1) {
            state->board[to_row][to_col] = PLAYER_1;
        }
    }
    state->current_player = state->current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
}

int is_game_over(game_state *state) {
    int player_1_count = 0;
    int player_2_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == PLAYER_1) {
                player_1_count++;
            } else if (state->board[i][j] == PLAYER_2) {
                player_2_count++;
            }
        }
    }
    if (player_1_count == 0 || player_2_count == 0) {
        return 1;
    }
    return 0;
}

int main() {
    game_state state;
    init_game(&state);
    print_board(&state);
    while (!is_game_over(&state)) {
        int from_row, from_col, to_row, to_col;
        printf("Player %c, enter your move (from row, from col, to row, to col): ", state.current_player);
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        make_move(&state, from_row - 1, from_col - 1, to_row - 1, to_col - 1);
        print_board(&state);
    }
    if (state.current_player == PLAYER_1) {
        printf("Player O wins!\n");
    } else {
        printf("Player X wins!\n");
    }
    return 0;
}