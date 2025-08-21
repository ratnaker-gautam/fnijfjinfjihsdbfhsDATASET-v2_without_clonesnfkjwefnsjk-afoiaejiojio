//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void drawBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE] = { { '-', '-', '-' }, { '-', '-', '-' }, { '-', '-', '-' } };
    int player = 1;

    while (1) {
        system("clear");
        drawBoard(board);
        printf("Player %d's turn\n", player);

        int x, y;
        if (player == 1) {
            x = 0;
            y = 0;
        } else {
            x = (rand() % 3) * 3;
            y = (rand() % 3) * 3;
        }

        while (board[x][y]!= '-') {
            x = (rand() % 3) * 3;
            y = (rand() % 3) * 3;
        }

        board[x][y] = (player == 1)? 'X' : 'O';

        if (checkWin(board)) {
            drawBoard(board);
            printf("Player %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    return 0;
}