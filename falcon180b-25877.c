//Falcon-180B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY '.'
#define X 'X'
#define O 'O'

void drawBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[ROWS][COLS]) {
    int i;

    // check rows
    for (i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // check columns
    for (i = 0; i < COLS; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

void playGame() {
    char board[ROWS][COLS] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    char player = X;
    int i, j, choice;

    srand(time(NULL));
    while (1) {
        system("clear");
        drawBoard(board);
        printf("Player %c's turn\n", player);

        i = 0;
        while (board[0][i]!= EMPTY) {
            i++;
        }
        j = 0;
        while (board[j][i]!= EMPTY) {
            j++;
        }

        board[0][i] = player;
        if (checkWin(board)) {
            printf("Player %c wins!\n", player);
            break;
        }

        player = (player == X)? O : X;
    }
}

int main() {
    playGame();
    return 0;
}