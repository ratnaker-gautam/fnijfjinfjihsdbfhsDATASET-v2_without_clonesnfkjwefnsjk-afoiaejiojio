//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: recursive
#include <stdlib.h>
#include <stdio.h>

#define BOARD_SIZE 3

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
{0, 0, 0},
{0, 0, 0}};

int is_board_full() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int has_player_won(int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int minimax(int player, int current_move) {
    if (has_player_won(player) || is_board_full()) {
        return 0;
    }

    int best_move = -1;
    int max_score = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                board[i][j] = player;
                int score = minimax(player, current_move + 1);
                board[i][j] = 0;

                if (score > max_score) {
                    max_score = score;
                    best_move = current_move;
                }
            }
        }
    }

    return max_score;
}

int main() {
    minimax(1, 0);

    return 0;
}