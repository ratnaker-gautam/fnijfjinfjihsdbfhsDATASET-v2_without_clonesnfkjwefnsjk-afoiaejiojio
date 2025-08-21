//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define WINNING_CONDITIONS \
    0, 1, 2, \
    3, 4, 5, \
    6, 7, 8, \
    0, 3, 6, \
    1, 4, 7, \
    2, 5, 8, \
    0, 4, 8, \
    2, 4, 6

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; ++i) {
        for (j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE]) {
    int win = 0;
    int i, j;
    for (i = 0; i < BOARD_SIZE; ++i) {
        for (j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == 'X' || board[i][j] == 'O') {
                int k;
                for (k = 0; k < BOARD_SIZE; ++k) {
                    if (((i == 0 && j == k) || (i == 1 && j == k + 1) ||
                        (i == 2 && j == k + 2)) &&
                        board[i][k] == board[i][j]) {
                        win = 1;
                        break;
                    } else if (((i == k && j == 0) || (i == k + 1 && j == 1) ||
                                 (i == k + 2 && j == 2)) &&
                               board[k][j] == board[i][j]) {
                        win = 1;
                        break;
                    }
                }
                if (win) {
                    break;
                }
            }
        }
        if (win) {
            break;
        }
    }
    return win;
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE];
    int player = 1;
    int choice;
    int i, j;

    for (i = 0; i < BOARD_SIZE; ++i) {
        for (j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = '-';
        }
    }

    while (1) {
        system("clear");
        print_board(board);
        printf("\nPlayer %d's turn\n", player);

        choice = rand() % BOARD_SIZE;
        i = choice / BOARD_SIZE;
        j = choice % BOARD_SIZE;

        if (board[i][j]!= '-') {
            continue;
        }

        board[i][j] = (player == 1)? 'X' : 'O';

        if (check_win(board)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    return 0;
}