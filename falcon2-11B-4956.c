//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct board {
    int spaces[3][3];
} board;

bool is_full(board board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.spaces[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

bool is_winner(board board, char player) {
    for (int i = 0; i < 3; i++) {
        if (board.spaces[i][0] == board.spaces[i][1] == board.spaces[i][2] == player) {
            return true;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (board.spaces[0][i] == board.spaces[1][i] == board.spaces[2][i] == player) {
            return true;
        }
    }
    if (board.spaces[0][0] == board.spaces[1][1] == board.spaces[2][2] == player) {
        return true;
    }
    if (board.spaces[0][2] == board.spaces[1][1] == board.spaces[2][0] == player) {
        return true;
    }
    return false;
}

int main() {
    board board;
    board.spaces[0][0] = 1;
    board.spaces[0][1] = 2;
    board.spaces[0][2] = 3;
    board.spaces[1][0] = 4;
    board.spaces[1][1] = 5;
    board.spaces[1][2] = 6;
    board.spaces[2][0] = 7;
    board.spaces[2][1] = 8;
    board.spaces[2][2] = 9;

    if (is_winner(board, 'X')) {
        printf("Player X wins!\n");
    } else if (is_winner(board, 'O')) {
        printf("Player O wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}