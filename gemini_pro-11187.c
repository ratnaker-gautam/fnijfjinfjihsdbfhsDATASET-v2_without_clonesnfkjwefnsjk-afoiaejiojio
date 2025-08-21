//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

enum {EMPTY, X, O};

typedef struct {
    int grid[3][3];
    int move_count;
    int player;
} game_state;

int evaluate(const game_state *state) {
    int winner = 0;

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (state->grid[i][0] == state->grid[i][1] && state->grid[i][1] == state->grid[i][2]) {
            winner = state->grid[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (state->grid[0][i] == state->grid[1][i] && state->grid[1][i] == state->grid[2][i]) {
            winner = state->grid[0][i];
        }
    }

    // Check diagonals
    if (state->grid[0][0] == state->grid[1][1] && state->grid[1][1] == state->grid[2][2]) {
        winner = state->grid[0][0];
    }
    if (state->grid[2][0] == state->grid[1][1] && state->grid[1][1] == state->grid[0][2]) {
        winner = state->grid[2][0];
    }

    if (winner == X) {
        return 10;
    } else if (winner == O) {
        return -10;
    } else {
        return 0;
    }
}

int minimax(game_state *state, int depth, int alpha, int beta) {
    int score = evaluate(state);

    if (score == 10 || score == -10 || state->move_count == 9) {
        return score;
    }

    if (depth == 0) {
        return score;
    }

    if (state->player == X) {
        int best_score = -10000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (state->grid[i][j] == EMPTY) {
                    state->grid[i][j] = X;
                    state->move_count++;
                    int score = minimax(state, depth - 1, alpha, beta);
                    state->grid[i][j] = EMPTY;
                    state->move_count--;
                    if (score > best_score) {
                        best_score = score;
                    }
                    if (best_score > alpha) {
                        alpha = best_score;
                    }
                    if (alpha >= beta) {
                        return best_score;
                    }
                }
            }
        }
        return best_score;
    } else {
        int best_score = 10000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (state->grid[i][j] == EMPTY) {
                    state->grid[i][j] = O;
                    state->move_count++;
                    int score = minimax(state, depth - 1, alpha, beta);
                    state->grid[i][j] = EMPTY;
                    state->move_count--;
                    if (score < best_score) {
                        best_score = score;
                    }
                    if (best_score < beta) {
                        beta = best_score;
                    }
                    if (alpha >= beta) {
                        return best_score;
                    }
                }
            }
        }
        return best_score;
    }
}

void print_grid(const game_state *state) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (state->grid[i][j] == EMPTY) {
                printf(" ");
            } else if (state->grid[i][j] == X) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    game_state state;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            state.grid[i][j] = EMPTY;
        }
    }
    state.move_count = 0;
    state.player = X;

    while (true) {
        print_grid(&state);
        printf("Your move: ");
        int x, y;
        scanf("%d %d", &x, &y);
        state.grid[x][y] = O;
        state.move_count++;
        state.player = X;

        int best_score = -10000;
        int best_move_x = -1;
        int best_move_y = -1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (state.grid[i][j] == EMPTY) {
                    state.grid[i][j] = X;
                    state.move_count++;
                    int score = minimax(&state, 2, -10000, 10000);
                    state.grid[i][j] = EMPTY;
                    state.move_count--;
                    if (score > best_score) {
                        best_score = score;
                        best_move_x = i;
                        best_move_y = j;
                    }
                }
            }
        }
        state.grid[best_move_x][best_move_y] = X;
        state.move_count++;
        state.player = O;

        if (evaluate(&state) == 10) {
            print_grid(&state);
            printf("You lose!\n");
            break;
        } else if (evaluate(&state) == -10) {
            print_grid(&state);
            printf("You win!\n");
            break;
        } else if (state.move_count == 9) {
            print_grid(&state);
            printf("Draw!\n");
            break;
        }
    }

    return 0;
}