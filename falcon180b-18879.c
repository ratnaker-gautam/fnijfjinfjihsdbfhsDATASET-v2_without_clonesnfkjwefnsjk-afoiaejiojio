//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

enum {
    X,
    O,
    EMPTY
};

void init_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(const char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int winner(const char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if ((board[i][0]!= EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
            (board[0][i]!= EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i])) {
            return 1;
        }
    }

    if ((board[0][0]!= EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
        (board[0][2]!= EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0])) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);

    while (1) {
        print_board(board);

        int x, y;
        if (winner(board) == 1) {
            printf("Player %d wins!\n", rand() % 2 + 1);
            break;
        }

        if (rand() % 2 == 0) {
            do {
                x = rand() % BOARD_SIZE;
                y = rand() % BOARD_SIZE;
            } while (board[x][y]!= EMPTY);

            board[x][y] = X;
        } else {
            do {
                x = rand() % BOARD_SIZE;
                y = rand() % BOARD_SIZE;
            } while (board[x][y]!= EMPTY);

            board[x][y] = O;
        }
    }

    return 0;
}