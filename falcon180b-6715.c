//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

enum {
    PLAYER1 = 1,
    PLAYER2 = 2,
    EMPTY = 0
};

void draw_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; ++i) {
        for (j = 0; j < BOARD_SIZE; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int i, j;

    // check rows
    for (i = 0; i < BOARD_SIZE; ++i) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // check columns
    for (j = 0; j < BOARD_SIZE; ++j) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    int player = PLAYER1;
    int x, y;

    srand(time(NULL));

    while (1) {
        system("clear");
        draw_board(board);
        printf("\nPlayer %d's turn\n", player);

        if (check_win(board, player)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;

        if (board[x][y] == EMPTY) {
            board[x][y] = player;
            player = (player == PLAYER1)? PLAYER2 : PLAYER1;
        } else {
            printf("\nInvalid move\n");
        }

        usleep(100000);
    }

    return 0;
}