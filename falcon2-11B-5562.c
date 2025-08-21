//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_MOVE_DEPTH 5
#define MAX_MOVES 128
#define MAX_POSITION 64
#define MAX_HASH_SIZE 512
#define PI 3.14159265358979323846
#define EPS 1e-8
#define LARGE_NUMBER 1e20

typedef struct {
    int x, y;
} Position;

typedef struct {
    int score;
    int move;
} Move;

typedef struct {
    int board[MAX_POSITION][MAX_POSITION];
    int castling[2];
    int en_passant_square;
    int halfmove_clock;
    int fullmove_number;
    int color_to_move;
    int last_move;
    int move_number;
    int ply_count;
} GameState;

typedef struct {
    int hash[MAX_HASH_SIZE];
} HashTable;

typedef struct {
    int score;
    int moves[MAX_MOVES];
} SearchTreeNode;

int move_score(GameState *state, int color, int move) {
    int score = 0;
    int piece_type = state->board[state->last_move % MAX_POSITION][move % MAX_POSITION];
    int piece_value = 0;
    int attack_value = 0;

    if (piece_type == -1) {
        return score;
    }

    switch (piece_type) {
        case 0:
            break;
        case 1:
            piece_value = 100;
            break;
        case 2:
            piece_value = 50;
            break;
        case 3:
            piece_value = 300;
            break;
        case 4:
            piece_value = 0;
            break;
        case 5:
            piece_value = -100;
            break;
        case 6:
            piece_value = -300;
            break;
        case 7:
            piece_value = -50;
            break;
        case 8:
            piece_value = -1000;
            break;
        default:
            break;
    }

    if (state->board[state->last_move % MAX_POSITION][move % MAX_POSITION]!= -1) {
        return score;
    }

    switch (state->board[state->last_move % MAX_POSITION][(move + 8) % MAX_POSITION]) {
        case 0:
            break;
        case 1:
            attack_value = 100;
            break;
        case 2:
            attack_value = 50;
            break;
        case 3:
            attack_value = 300;
            break;
        case 4:
            attack_value = 0;
            break;
        case 5:
            attack_value = -100;
            break;
        case 6:
            attack_value = -300;
            break;
        case 7:
            attack_value = -50;
            break;
        case 8:
            attack_value = -1000;
            break;
        default:
            break;
    }

    if (state->board[state->last_move % MAX_POSITION][(move + 16) % MAX_POSITION]!= -1) {
        attack_value = -attack_value;
    }

    if (state->board[state->last_move % MAX_POSITION][(move + 24) % MAX_POSITION]!= -1) {
        attack_value = -attack_value;
    }

    if (state->board[state->last_move % MAX_POSITION][(move + 32) % MAX_POSITION]!= -1) {
        attack_value = -attack_value;
    }

    score += piece_value - attack_value;

    return score;
}

Move select_move(GameState *state, int color, int depth) {
    Move best_move;
    int best_score = -LARGE_NUMBER;
    int move_number = 0;

    for (int i = 0; i < MAX_MOVES; i++) {
        if (state->board[state->last_move % MAX_POSITION][i % MAX_POSITION]!= -1) {
            continue;
        }

        Move move;
        move.move = i;
        move.score = -LARGE_NUMBER;

        for (int j = 0; j < depth; j++) {
            GameState copy = *state;
            int score = -LARGE_NUMBER;
            int best_move_number = 0;
            Move best_move;

            for (int k = 0; k < MAX_MOVES; k++) {
                Move move;
                move.move = k;
                move.score = -LARGE_NUMBER;

                if (move.move == i) {
                    continue;
                }

                copy.board[state->last_move % MAX_POSITION][i % MAX_POSITION] = state->board[state->last_move % MAX_POSITION][move.move % MAX_POSITION];
                copy.board[state->last_move % MAX_POSITION][move.move % MAX_POSITION] = -1;
                copy.castling[state->color_to_move] = state->castling[state->color_to_move];
                copy.en_passant_square = state->en_passant_square;
                copy.halfmove_clock = state->halfmove_clock;
                copy.fullmove_number = state->fullmove_number;
                copy.color_to_move = state->color_to_move;
                copy.last_move = state->last_move;
                copy.move_number = state->move_number;
                copy.ply_count = state->ply_count;

                score = move_score(&copy, state->color_to_move, move.move);

                if (score > best_score) {
                    best_score = score;
                    best_move_number = k;
                    best_move = move;
                }
            }

            if (best_score >= 0) {
                move.score = best_score;
                move.move = best_move_number;
            }

            if (best_score > best_score) {
                best_move = move;
                best_score = best_score;
            }
        }

        if (best_score >= 0) {
            move.score = best_score;
            move.move = move_number;
        }

        if (move.score > best_score) {
            best_score = move.score;
            best_move = move;
            move_number = move_number;
        }
    }

    return best_move;
}

int main() {
    srand(time(NULL));

    GameState game;
    game.board[0][0] = -1;
    game.castling[0] = 0;
    game.castling[1] = 0;
    game.en_passant_square = -1;
    game.halfmove_clock = 0;
    game.fullmove_number = 1;
    game.color_to_move = 1;
    game.last_move = 0;
    game.move_number = 0;
    game.ply_count = 0;

    int color = 1;
    int depth = MAX_MOVE_DEPTH;

    Move move;

    while (game.color_to_move == color) {
        game.halfmove_clock++;
        game.fullmove_number++;

        if (game.halfmove_clock % 2 == 0) {
            game.color_to_move = -game.color_to_move;
        }

        move = select_move(&game, color, depth);

        game.last_move = move.move;
        game.board[game.last_move % MAX_POSITION][move.move % MAX_POSITION] = -1;
        game.castling[color] = game.board[game.last_move % MAX_POSITION][move.move % MAX_POSITION];

        game.en_passant_square = -1;
        game.halfmove_clock = 0;
        game.fullmove_number = 1;
        game.color_to_move = 1;
        game.move_number = 0;
        game.ply_count = 0;

        printf("Move: %d %d\n", move.move, move.score);

        if (game.fullmove_number % 10000 == 0) {
            printf("Iteration %d\n", game.fullmove_number);
        }

        if (game.move_number >= MAX_MOVE_DEPTH) {
            break;
        }

        depth--;
    }

    return 0;
}