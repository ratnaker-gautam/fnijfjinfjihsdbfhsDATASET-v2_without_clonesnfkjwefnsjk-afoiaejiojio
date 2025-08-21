//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define X 'X'
#define O 'O'
#define EMPTY ' '

#define BOARD_SIZE 3

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
    int game_over;
} game_state;

void init_game(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            state->board[i][j] = EMPTY;
        }
    }
    state->current_player = X;
    state->game_over = 0;
}

void print_board(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(game_state *state) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (state->board[i][0] != EMPTY && state->board[i][0] == state->board[i][1] && state->board[i][1] == state->board[i][2]) {
            return state->board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (state->board[0][i] != EMPTY && state->board[0][i] == state->board[1][i] && state->board[1][i] == state->board[2][i]) {
            return state->board[0][i];
        }
    }

    // Check diagonals
    if (state->board[0][0] != EMPTY && state->board[0][0] == state->board[1][1] && state->board[1][1] == state->board[2][2]) {
        return state->board[0][0];
    }
    if (state->board[0][2] != EMPTY && state->board[0][2] == state->board[1][1] && state->board[1][1] == state->board[2][0]) {
        return state->board[0][2];
    }

    return EMPTY;
}

int minimax(game_state *state, int depth, int alpha, int beta) {
    // Check if the game is over
    int winner = check_winner(state);
    if (winner != EMPTY) {
        if (winner == X) {
            return -10;
        } else if (winner == O) {
            return 10;
        } else {
            return 0;
        }
    }

    // Check if the game is a draw
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == EMPTY) {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return 0;
    }

    // Maximize for X and minimize for O
    int best_score;
    if (state->current_player == X) {
        best_score = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (state->board[i][j] == EMPTY) {
                    state->board[i][j] = X;
                    int score = minimax(state, depth + 1, alpha, beta);
                    state->board[i][j] = EMPTY;
                    best_score = fmax(best_score, score);
                    alpha = fmax(alpha, score);
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (state->board[i][j] == EMPTY) {
                    state->board[i][j] = O;
                    int score = minimax(state, depth + 1, alpha, beta);
                    state->board[i][j] = EMPTY;
                    best_score = fmin(best_score, score);
                    beta = fmin(beta, score);
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }
    }

    return best_score;
}

void make_best_move(game_state *state) {
    int best_score = -1000;
    int best_i = -1;
    int best_j = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == EMPTY) {
                state->board[i][j] = state->current_player;
                int score = minimax(state, 0, -1000, 1000);
                state->board[i][j] = EMPTY;
                if (score > best_score) {
                    best_score = score;
                    best_i = i;
                    best_j = j;
                }
            }
        }
    }

    state->board[best_i][best_j] = state->current_player;
}

int main() {
    game_state state;
    init_game(&state);

    while (!state.game_over) {
        print_board(&state);

        if (state.current_player == X) {
            printf("X's turn:\n");
            int i, j;
            scanf("%d %d", &i, &j);
            state.board[i - 1][j - 1] = X;
        } else {
            make_best_move(&state);
        }

        state.current_player = state.current_player == X ? O : X;

        int winner = check_winner(&state);
        if (winner != EMPTY) {
            state.game_over = 1;
            if (winner == X) {
                printf("X wins!\n");
            } else if (winner == O) {
                printf("O wins!\n");
            } else {
                printf("Tie!\n");
            }
        }
    }

    return 0;
}