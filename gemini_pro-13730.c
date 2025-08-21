//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} game_state;

void init_game(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                state->board[i][j] = EMPTY;
            } else if (i < 3) {
                state->board[i][j] = PLAYER2;
            } else if (i > 4) {
                state->board[i][j] = PLAYER1;
            }
        }
    }
    state->current_player = PLAYER1;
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
    if (state->board[from_row][from_col] != state->current_player) {
        return 0;
    }
    if (state->board[to_row][to_col] != EMPTY) {
        return 0;
    }
    if (abs(to_row - from_row) != 1 || abs(to_col - from_col) != 1) {
        return 0;
    }
    return 1;
}

int make_move(game_state *state, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(state, from_row, from_col, to_row, to_col)) {
        return 0;
    }
    state->board[to_row][to_col] = state->board[from_row][from_col];
    state->board[from_row][from_col] = EMPTY;
    if (abs(to_row - from_row) == 2) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        state->board[mid_row][mid_col] = EMPTY;
    }
    state->current_player = state->current_player == PLAYER1 ? PLAYER2 : PLAYER1;
    return 1;
}

int is_game_over(game_state *state) {
    int player1_count = 0;
    int player2_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == PLAYER1) {
                player1_count++;
            } else if (state->board[i][j] == PLAYER2) {
                player2_count++;
            }
        }
    }
    if (player1_count == 0 || player2_count == 0) {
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
        printf("Player %c's turn:\n", state.current_player);
        printf("Enter the coordinates of the piece you want to move (row, col): ");
        scanf("%d %d", &from_row, &from_col);
        printf("Enter the coordinates of the square you want to move to (row, col): ");
        scanf("%d %d", &to_row, &to_col);
        if (make_move(&state, from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
            print_board(&state);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    if (state.current_player == PLAYER1) {
        printf("Player %c wins!\n", PLAYER2);
    } else {
        printf("Player %c wins!\n", PLAYER1);
    }
    return 0;
}