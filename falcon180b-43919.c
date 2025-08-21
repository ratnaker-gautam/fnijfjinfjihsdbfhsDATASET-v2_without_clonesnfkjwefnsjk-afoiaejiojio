//Falcon-180B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2

void drawBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == EMPTY) {
                printf(" ");
            } else if (board[i][j] == PLAYER1) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

int checkWin(int board[ROWS][COLS]) {
    int i;

    // Check rows
    for (i = 0; i < ROWS; i++) {
        if (board[i][0]!= EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < COLS; i++) {
        if (board[0][i]!= EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0]!= EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2]!= EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(0));
    int board[ROWS][COLS];

    // Initialize board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Place Xs and Os
    int player = PLAYER1;
    while (1) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (board[row][col]!= EMPTY);

        board[row][col] = player;
        drawBoard(board);

        if (checkWin(board)) {
            printf("Player %d wins!\n", player + 1);
            break;
        }

        player =!player;
    }

    return 0;
}