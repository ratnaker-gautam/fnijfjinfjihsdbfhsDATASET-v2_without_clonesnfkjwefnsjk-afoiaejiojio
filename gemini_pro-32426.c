//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char next_player;
    bool game_over;
} game_state;

void print_board(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(game_state *state, int row, int col) {
    return state->board[row][col] == EMPTY;
}

void make_move(game_state *state, int row, int col) {
    state->board[row][col] = state->next_player;
    state->next_player = (state->next_player == PLAYER1) ? PLAYER2 : PLAYER1;
}

bool is_game_over(game_state *state) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (state->board[i][0] != EMPTY && state->board[i][0] == state->board[i][1] && state->board[i][1] == state->board[i][2]) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (state->board[0][j] != EMPTY && state->board[0][j] == state->board[1][j] && state->board[1][j] == state->board[2][j]) {
            return true;
        }
    }

    // Check diagonals
    if (state->board[0][0] != EMPTY && state->board[0][0] == state->board[1][1] && state->board[1][1] == state->board[2][2]) {
        return true;
    }
    if (state->board[0][2] != EMPTY && state->board[0][2] == state->board[1][1] && state->board[1][1] == state->board[2][0]) {
        return true;
    }

    // Check for a tie
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == EMPTY) {
                return false;
            }
        }
    }

    return true;
}

int minimax(game_state *state, int depth, bool maximizing_player) {
    // If the game is over, return the score
    if (is_game_over(state)) {
        if (state->next_player == PLAYER1) {
            return -1;
        } else if (state->next_player == PLAYER2) {
            return 1;
        } else {
            return 0;
        }
    }

    // If it's the maximizing player's turn, find the best move
    if (maximizing_player) {
        int best_score = -2;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (is_valid_move(state, i, j)) {
                    make_move(state, i, j);
                    int score = minimax(state, depth + 1, false);
                    if (score > best_score) {
                        best_score = score;
                    }
                    make_move(state, i, j);  // Undo the move
                }
            }
        }
        return best_score;
    }

    // If it's the minimizing player's turn, find the worst move
    else {
        int best_score = 2;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (is_valid_move(state, i, j)) {
                    make_move(state, i, j);
                    int score = minimax(state, depth + 1, true);
                    if (score < best_score) {
                        best_score = score;
                    }
                    make_move(state, i, j);  // Undo the move
                }
            }
        }
        return best_score;
    }
}

int find_best_move(game_state *state) {
    int best_score = -2;
    int best_move_row = -1;
    int best_move_col = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(state, i, j)) {
                make_move(state, i, j);
                int score = minimax(state, 0, false);
                if (score > best_score) {
                    best_score = score;
                    best_move_row = i;
                    best_move_col = j;
                }
                make_move(state, i, j);  // Undo the move
            }
        }
    }

    return best_move_row * BOARD_SIZE + best_move_col;
}

void play_game() {
    game_state state;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            state.board[i][j] = EMPTY;
        }
    }
    state.next_player = PLAYER1;
    state.game_over = false;

    while (!state.game_over) {
        print_board(&state);

        if (state.next_player == PLAYER1) {
            int move = find_best_move(&state);
            int row = move / BOARD_SIZE;
            int col = move % BOARD_SIZE;
            make_move(&state, row, col);
        } else {
            int row, col;
            do {
                printf("Enter your move (row, column): ");
                scanf("%d %d", &row, &col);
            } while (!is_valid_move(&state, row, col));
            make_move(&state, row, col);
        }

        state.game_over = is_game_over(&state);
    }

    print_board(&state);

    if (state.next_player == PLAYER1) {
        printf("Player 1 wins!\n");
    } else if (state.next_player == PLAYER2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

int main() {
    play_game();
    return 0;
}