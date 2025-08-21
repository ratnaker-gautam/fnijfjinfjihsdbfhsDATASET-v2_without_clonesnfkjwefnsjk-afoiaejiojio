//Falcon-180B DATASET v1.0 Category: Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
    }

    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return 1;
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

int main() {
    srand(time(0));
    char board[SIZE][SIZE];
    initBoard(board);
    int turn = 0;

    while (1) {
        printBoard(board);
        int x, y;
        if (turn % 2 == 0) {
            printf("Player 1's turn.\n");
            scanf("%d %d", &x, &y);
            x--; y--;
            if (board[x][y]!= '.') {
                printf("Invalid move.\n");
                continue;
            }
            board[x][y] = 'X';
            if (checkWin(board)) {
                printf("Player 1 wins!\n");
                break;
            }
        } else {
            printf("Player 2's turn.\n");
            scanf("%d %d", &x, &y);
            x--; y--;
            if (board[x][y]!= '.') {
                printf("Invalid move.\n");
                continue;
            }
            board[x][y] = 'O';
            if (checkWin(board)) {
                printf("Player 2 wins!\n");
                break;
            }
        }
        turn++;
    }

    return 0;
}