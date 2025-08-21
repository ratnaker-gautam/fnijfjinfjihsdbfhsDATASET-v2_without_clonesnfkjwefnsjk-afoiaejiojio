//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int check_win(int board[3][3], int player) {
    int win = 0;
    if (board[0][0] == player && board[0][1] == player && board[0][2] == player) {
        win = 1;
    }
    if (board[1][0] == player && board[1][1] == player && board[1][2] == player) {
        win = 1;
    }
    if (board[2][0] == player && board[2][1] == player && board[2][2] == player) {
        win = 1;
    }
    if (board[0][0] == player && board[1][0] == player && board[2][0] == player) {
        win = 1;
    }
    if (board[0][1] == player && board[1][1] == player && board[2][1] == player) {
        win = 1;
    }
    if (board[0][2] == player && board[1][2] == player && board[2][2] == player) {
        win = 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        win = 1;
    }
    if (board[2][0] == player && board[1][1] == player && board[0][2] == player) {
        win = 1;
    }
    return win;
}

int ttt_ai(int board[3][3], int player) {
    int best_move = -1;
    int score = -1000;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                board[i][j] = player;
                int win = check_win(board, player);
                if (win == 1) {
                    score = 1000;
                    best_move = i * 3 + j;
                } else {
                    score = -1000;
                }
                board[i][j] = 0;
            }
        }
    }
    return best_move;
}

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player = 1;
    int move = ttt_ai(board, player);
    if (move == -1) {
        printf("Draw\n");
    } else {
        printf("Player %d wins!\n", move / 3 + 1);
    }
    return 0;
}