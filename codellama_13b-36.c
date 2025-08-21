//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void make_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col, char player) {
    board[row][col] = player;
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row_win = 1, col_win = 1, diag_win = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        row_win &= (board[i][0] == player);
        col_win &= (board[0][i] == player);
        diag_win &= (board[i][i] == player);
    }
    return row_win | col_win | diag_win;
}

void make_random_move(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    do {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
    } while (board[row][col] != ' ');
    make_move(board, row, col, player);
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    char player = PLAYER1;
    while (1) {
        print_board(board);
        if (check_win(board, player)) {
            printf("Player %c wins!\n", player);
            break;
        }
        make_random_move(board, player);
        player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    }
    return 0;
}