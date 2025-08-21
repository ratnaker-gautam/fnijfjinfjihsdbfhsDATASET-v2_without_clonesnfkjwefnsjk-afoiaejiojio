//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 128
#define INFINITY 10000

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int score;
} GameState;

void initialize_board(GameState *state) {
    const char *initial_board[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++)
        strncpy(state->board[i], initial_board[i], BOARD_SIZE);
    state->score = 0;
}

void print_board(const GameState *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++)
            putchar(state->board[i][j]);
        putchar('\n');
    }
}

bool is_valid_move(const GameState *state, int from_x, int from_y, int to_x, int to_y) {
    // Simplified check: just check if the target square is empty or contains an opponent's piece.
    char piece = state->board[from_x][from_y];
    return (to_x >= 0 && to_x < BOARD_SIZE && to_y >= 0 && to_y < BOARD_SIZE &&
            (state->board[to_x][to_y] == '.' || 
             (piece >= 'A' && state->board[to_x][to_y] >= 'a') || 
             (piece >= 'a' && state->board[to_x][to_y] <= 'Z')));
}

void make_move(GameState *state, int from_x, int from_y, int to_x, int to_y) {
    state->board[to_x][to_y] = state->board[from_x][from_y];
    state->board[from_x][from_y] = '.';
}

int evaluate_board(const GameState *state) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = state->board[i][j];
            if (piece >= 'A' && piece <= 'Z') score += (piece == 'P') ? 1 : (piece == 'R') ? 5 : (piece == 'N') ? 3 : (piece == 'B') ? 3 : (piece == 'Q') ? 9 : (piece == 'K') ? 0 : 0;
            if (piece >= 'a' && piece <= 'z') score -= (piece == 'p') ? 1 : (piece == 'r') ? 5 : (piece == 'n') ? 3 : (piece == 'b') ? 3 : (piece == 'q') ? 9 : (piece == 'k') ? 0 : 0;
        }
    }
    return score;
}

int minimax(GameState *state, int depth, int alpha, int beta, bool maximizing_player) {
    if (depth == 0) return evaluate_board(state);

    int best_value = maximizing_player ? -INFINITY : INFINITY;

    for (int from_x = 0; from_x < BOARD_SIZE; from_x++) {
        for (int from_y = 0; from_y < BOARD_SIZE; from_y++) {
            for (int to_x = 0; to_x < BOARD_SIZE; to_x++) {
                for (int to_y = 0; to_y < BOARD_SIZE; to_y++) {
                    if (is_valid_move(state, from_x, from_y, to_x, to_y)) {
                        GameState new_state = *state;
                        make_move(&new_state, from_x, from_y, to_x, to_y);
                        int board_value = minimax(&new_state, depth - 1, alpha, beta, !maximizing_player);
                        if (maximizing_player) {
                            best_value = (board_value > best_value) ? board_value : best_value;
                            alpha = (alpha > best_value) ? alpha : best_value;
                        } else {
                            best_value = (board_value < best_value) ? board_value : best_value;
                            beta = (beta < best_value) ? beta : best_value;
                        }
                        if (beta <= alpha) break; // Alpha-Beta pruning
                    }
                }
            }
        }
    }
    return best_value;
}

void get_best_move(GameState *state, int *from_x, int *from_y, int *to_x, int *to_y) {
    int best_value = -INFINITY;
    for (int from_i = 0; from_i < BOARD_SIZE; from_i++) {
        for (int from_j = 0; from_j < BOARD_SIZE; from_j++) {
            for (int to_i = 0; to_i < BOARD_SIZE; to_i++) {
                for (int to_j = 0; to_j < BOARD_SIZE; to_j++) {
                    if (is_valid_move(state, from_i, from_j, to_i, to_j)) {
                        GameState new_state = *state;
                        make_move(&new_state, from_i, from_j, to_i, to_j);
                        int board_value = minimax(&new_state, 3, -INFINITY, INFINITY, false);
                        if (board_value > best_value) {
                            best_value = board_value;
                            *from_x = from_i;
                            *from_y = from_j;
                            *to_x = to_i;
                            *to_y = to_j;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    GameState game_state;
    initialize_board(&game_state);

    while (true) {
        print_board(&game_state);
        int from_x, from_y, to_x, to_y;
        get_best_move(&game_state, &from_x, &from_y, &to_x, &to_y);
        make_move(&game_state, from_x, from_y, to_x, to_y);
        printf("AI moved from (%d, %d) to (%d, %d)\n", from_x, from_y, to_x, to_y);
        // Here you can add user interaction for the human player to make moves
    }

    return 0;
}