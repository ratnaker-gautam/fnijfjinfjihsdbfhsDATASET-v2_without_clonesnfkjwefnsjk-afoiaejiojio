//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY 0
#define X 1
#define O 2

int board[BOARD_SIZE][BOARD_SIZE];

int check_winner(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j]!= EMPTY && (i == j || (i + j) == BOARD_SIZE - 1)) {
                return board[i][j];
            }
        }
    }
    return EMPTY;
}

void display_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board[i][j] == EMPTY? '.' : 'X' + board[i][j]);
        }
        printf("\n");
    }
}

void set_board(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player;
                break;
            }
        }
    }
}

void random_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = X;
            } else {
                board[i][j] = O;
            }
        }
    }
}

void play_game() {
    int player, board[BOARD_SIZE][BOARD_SIZE];
    int winner = check_winner(board);
    if (winner!= EMPTY) {
        printf("Player %d wins!\n", winner);
        return;
    }
    random_board();
    display_board(board);
    for (player = 1; player <= BOARD_SIZE * BOARD_SIZE; player++) {
        int row, col;
        for (row = 0; row < BOARD_SIZE; row++) {
            for (col = 0; col < BOARD_SIZE; col++) {
                if (board[row][col] == EMPTY) {
                    set_board(board, player);
                    break;
                }
            }
            if (board[row][col]!= EMPTY) {
                break;
            }
        }
        display_board(board);
        winner = check_winner(board);
        if (winner!= EMPTY) {
            printf("Player %d wins!\n", winner);
            return;
        }
    }
    printf("Draw!\n");
}

int main() {
    int player;
    printf("Player 1: X, Player 2: O\n");
    for (player = 1; player <= BOARD_SIZE * BOARD_SIZE; player++) {
        play_game();
    }
    return 0;
}