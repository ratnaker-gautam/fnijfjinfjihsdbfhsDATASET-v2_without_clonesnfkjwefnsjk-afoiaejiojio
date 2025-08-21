//Falcon-180B DATASET v1.0 Category: Table Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define BOARD_MAX 9
#define WINNING_VALUE 15

void drawBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf(" %d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i])) {
            return 1;
        }
    }
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0])) {
        return 1;
    }
    return 0;
}

int checkTie(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j]!= BOARD_MAX) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int board[BOARD_SIZE][BOARD_SIZE];
    int player = 1;
    int choice;
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = BOARD_MAX;
        }
    }

    while (1) {
        system("clear");
        drawBoard(board);
        printf("\nPlayer %d's turn\n", player);

        choice = rand() % BOARD_SIZE;
        i = choice / BOARD_SIZE;
        j = choice % BOARD_SIZE;

        if (board[i][j]!= BOARD_MAX) {
            continue;
        }

        board[i][j] = player;

        if (checkWin(board)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        } else if (checkTie(board)) {
            printf("\nTie game!\n");
            break;
        }

        player =!player;
    }

    return 0;
}