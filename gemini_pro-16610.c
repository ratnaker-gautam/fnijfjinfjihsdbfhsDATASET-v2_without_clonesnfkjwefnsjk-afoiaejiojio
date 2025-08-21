//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0
#define MAX_DEPTH 6

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int depth;
} State;

typedef struct {
    int from_x;
    int from_y;
    int to_x;
    int to_y;
} Move;

void print_board(State *state) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            char piece = ' ';
            switch (state->board[x][y]) {
                case WHITE:
                    piece = 'W';
                    break;
                case BLACK:
                    piece = 'B';
                    break;
                case EMPTY:
                    piece = '-';
                    break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(State *state, Move *move) {
    int from_x = move->from_x;
    int from_y = move->from_y;
    int to_x = move->to_x;
    int to_y = move->to_y;

    if (from_x < 0 || from_x >= BOARD_SIZE) {
        return 0;
    }
    if (from_y < 0 || from_y >= BOARD_SIZE) {
        return 0;
    }
    if (to_x < 0 || to_x >= BOARD_SIZE) {
        return 0;
    }
    if (to_y < 0 || to_y >= BOARD_SIZE) {
        return 0;
    }

    if (state->board[from_x][from_y] == EMPTY) {
        return 0;
    }
    if (state->board[from_x][from_y] == state->turn) {
        return 1;
    }

    return 0;
}

void make_move(State *state, Move *move) {
    int from_x = move->from_x;
    int from_y = move->from_y;
    int to_x = move->to_x;
    int to_y = move->to_y;

    state->board[to_x][to_y] = state->board[from_x][from_y];
    state->board[from_x][from_y] = EMPTY;

    if (state->turn == WHITE) {
        state->turn = BLACK;
    } else {
        state->turn = WHITE;
    }
}

int evaluate_state(State *state) {
    int score = 0;

    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (state->board[x][y] == WHITE) {
                score++;
            } else if (state->board[x][y] == BLACK) {
                score--;
            }
        }
    }

    return score;
}

int min_max(State *state, int depth) {
    if (depth == 0) {
        return evaluate_state(state);
    }

    int best_score = -100000;

    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (state->board[x][y] == state->turn) {
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (abs(i) + abs(j) != 1) {
                            continue;
                        }

                        int to_x = x + i;
                        int to_y = y + j;

                        if (!is_valid_move(state, &(Move){x, y, to_x, to_y})) {
                            continue;
                        }

                        make_move(state, &(Move){x, y, to_x, to_y});

                        int score = -min_max(state, depth - 1);

                        if (score > best_score) {
                            best_score = score;
                        }

                        make_move(state, &(Move){to_x, to_y, x, y});
                    }
                }
            }
        }
    }

    return best_score;
}

Move get_best_move(State *state) {
    int best_score = -100000;
    Move best_move;

    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (state->board[x][y] == state->turn) {
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (abs(i) + abs(j) != 1) {
                            continue;
                        }

                        int to_x = x + i;
                        int to_y = y + j;

                        if (!is_valid_move(state, &(Move){x, y, to_x, to_y})) {
                            continue;
                        }

                        make_move(state, &(Move){x, y, to_x, to_y});

                        int score = -min_max(state, MAX_DEPTH - 1);

                        if (score > best_score) {
                            best_score = score;
                            best_move = (Move){x, y, to_x, to_y};
                        }

                        make_move(state, &(Move){to_x, to_y, x, y});
                    }
                }
            }
        }
    }

    return best_move;
}

int main() {
    srand(time(NULL));

    State state;
    memset(&state, 0, sizeof(state));
    state.board[3][3] = WHITE;
    state.board[4][4] = WHITE;
    state.board[3][4] = BLACK;
    state.board[4][3] = BLACK;
    state.turn = WHITE;
    state.depth = MAX_DEPTH;

    print_board(&state);

    while (1) {
        Move move = get_best_move(&state);
        make_move(&state, &move);
        print_board(&state);

        if (evaluate_state(&state) == 0) {
            printf("Draw!\n");
            break;
        }

        if (evaluate_state(&state) > 0) {
            printf("White wins!\n");
            break;
        }

        if (evaluate_state(&state) < 0) {
            printf("Black wins!\n");
            break;
        }
    }

    return 0;
}