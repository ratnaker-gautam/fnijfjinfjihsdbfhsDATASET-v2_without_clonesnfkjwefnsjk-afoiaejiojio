//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROW_SIZE 8
#define COL_SIZE 8
#define PIECE_SIZE 32
#define BOARD_SIZE (ROW_SIZE * COL_SIZE)

typedef struct {
    char color; /* Red or Black */
    char row;   /* Row coordinate */
    char col;   /* Column coordinate */
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE]; /* Board array */
    char turn; /* Current player's turn */
} Game;

void init_board(Game *game); /* Initialize board with empty pieces */
void print_board(const Game *game); /* Print the current board state */
void move_piece(Game *game, int row, int col, char color); /* Move a piece to a new position */
void end_game(Game *game); /* Check for game over and print the winner */

#define RED 1
#define BLACK 2

int main() {
    Game game;

    init_board(&game);

    char move = 'a'; /* Start with White as first player */
    int row = 0, col = 0;

    while (1) {
        print_board(&game);
        printf("Your move: %c (%d, %d)\n", move, row, col);

        if (move == 'q') {
            break;
        }

        move_piece(&game, row, col, move == 'r' ? RED : BLACK);

        if (game.turn == BLACK) {
            move = 'a';
        } else {
            move = 'q';
        }

        row = 0, col = 0;
    }

    end_game(&game);

    return 0;
}

void init_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->pieces[i * COL_SIZE + j].color = 0;
            game->pieces[i * COL_SIZE + j].row = i;
            game->pieces[i * COL_SIZE + j].col = j;
        }
    }

    game->turn = RED;
}

void print_board(const Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", game->pieces[i * COL_SIZE + j].color == RED ? 'R' : 'B');
        }
        printf("\n");
    }
}

void move_piece(Game *game, int row, int col, char color) {
    int piece_index = (row * COL_SIZE + col) * 32;
    Piece *piece = &game->pieces[piece_index];

    if (piece->color == 0) {
        piece->color = color;
        piece->row = row;
        piece->col = col;
    }
}

void end_game(Game *game) {
    int winner = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->pieces[i * COL_SIZE + j].color == RED) {
                if (winner == -1) {
                    winner = i * COL_SIZE + j;
                } else {
                    winner = -1;
                    break;
                }
            }
        }
    }

    if (winner == -1) {
        printf("Game over! No winner found.\n");
    } else {
        printf("Game over! %c wins! (%d, %d)\n", game->pieces[winner].color == RED ? 'R' : 'B', winner / COL_SIZE, winner % COL_SIZE);
    }
}