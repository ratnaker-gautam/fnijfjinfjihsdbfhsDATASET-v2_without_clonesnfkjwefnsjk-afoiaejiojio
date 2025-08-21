//Falcon-180B DATASET v1.0 Category: Table Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3

void drawBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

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
    int board[ROWS][COLS] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player = 1;

    while (1) {
        system("clear");
        drawBoard(board);
        printf("Player %d's turn.\n", player);

        int row, col;
        if (player % 2 == 1) {
            row = 0;
            col = 0;
        } else {
            row = 2;
            col = 1;
        }

        while (board[row][col]!= 0) {
            printf("Invalid move. Try again.\n");
            row = (row + 1) % ROWS;
            col = (col + 1) % COLS;
        }

        board[row][col] = player;
        player++;

        if (checkWin(board)) {
            printf("Player %d wins!\n", player - 1);
            break;
        } else if (player == 9) {
            printf("It's a tie.\n");
            break;
        }
    }

    return 0;
}