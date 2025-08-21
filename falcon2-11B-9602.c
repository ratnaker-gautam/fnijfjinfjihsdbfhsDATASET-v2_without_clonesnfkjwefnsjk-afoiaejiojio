//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TURN 9

typedef struct {
    int board[3][3];
    int winner;
} TicTacToe;

void printBoard(TicTacToe board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board.board[i][j] == 1? 'X' : board.board[i][j] == 2? 'O' : '-');
        }
        printf("\n");
    }
    printf("Winner: %d\n", board.winner);
}

int checkWinner(TicTacToe board) {
    if (board.board[0][0] == board.board[0][1] && board.board[0][0] == board.board[0][2] && board.board[0][0]!= 0) {
        return board.board[0][0];
    }
    if (board.board[1][0] == board.board[1][1] && board.board[1][0] == board.board[1][2] && board.board[1][0]!= 0) {
        return board.board[1][0];
    }
    if (board.board[2][0] == board.board[2][1] && board.board[2][0] == board.board[2][2] && board.board[2][0]!= 0) {
        return board.board[2][0];
    }
    if (board.board[0][0] == board.board[1][0] && board.board[0][0] == board.board[2][0] && board.board[0][0]!= 0) {
        return board.board[0][0];
    }
    if (board.board[0][1] == board.board[1][1] && board.board[0][1] == board.board[2][1] && board.board[0][1]!= 0) {
        return board.board[0][1];
    }
    if (board.board[0][2] == board.board[1][2] && board.board[0][2] == board.board[2][2] && board.board[0][2]!= 0) {
        return board.board[0][2];
    }
    if (board.board[0][0] == board.board[1][1] && board.board[0][0] == board.board[2][2] && board.board[0][0]!= 0) {
        return board.board[0][0];
    }
    if (board.board[0][2] == board.board[1][1] && board.board[0][2] == board.board[2][0] && board.board[0][2]!= 0) {
        return board.board[0][2];
    }
    return 0;
}

int minimax(TicTacToe board, int depth, int player) {
    if (checkWinner(board)!= 0) {
        return checkWinner(board);
    }
    if (player == MAX_TURN) {
        int bestScore = -100;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.board[i][j] == 0) {
                    TicTacToe temp = board;
                    temp.board[i][j] = 2 - player;
                    if (depth == 0 || depth == 1 || player == 0) {
                        bestScore = bestScore < minimax(temp, depth + 1, -player)? bestScore : minimax(temp, depth + 1, -player);
                    } else {
                        bestScore = bestScore < minimax(temp, depth + 1, -player)? bestScore : bestScore < minimax(temp, depth + 1, player)? bestScore : minimax(temp, depth + 1, player);
                    }
                    temp.board[i][j] = 0;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 100;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.board[i][j] == 0) {
                    TicTacToe temp = board;
                    temp.board[i][j] = player;
                    if (depth == 0 || depth == 1 || player == 0) {
                        bestScore = bestScore > minimax(temp, depth + 1, -player)? bestScore : minimax(temp, depth + 1, -player);
                    } else {
                        bestScore = bestScore > minimax(temp, depth + 1, -player)? bestScore : bestScore > minimax(temp, depth + 1, player)? bestScore : minimax(temp, depth + 1, player);
                    }
                    temp.board[i][j] = 0;
                }
            }
        }
        return bestScore;
    }
}

int main() {
    srand(time(NULL));
    TicTacToe board = {{0, 0, 0}, 0};
    while (1) {
        printBoard(board);
        int choice = 0;
        printf("Player 1, choose your move: ");
        scanf("%d %d", &board.board[0][0], &board.board[0][1]);
        choice = minimax(board, 0, 1);
        board.winner = choice;
        printf("Player 2, choose your move: ");
        scanf("%d %d", &board.board[1][0], &board.board[1][1]);
        choice = minimax(board, 0, 2);
        board.winner = choice;
        printf("Player 2 wins!\n");
        break;
    }
    return 0;
}