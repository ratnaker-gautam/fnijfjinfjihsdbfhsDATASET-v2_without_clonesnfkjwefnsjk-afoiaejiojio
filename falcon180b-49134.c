//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 5

void initBoard(char board[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void generateRandomPosition(int *row, int *col) {
    *row = rand() % ROWS;
    *col = rand() % COLS;
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int playerTurns = 0, computerTurns = 0;

    while (1) {
        system("clear");
        printBoard(board);

        int row, col;
        generateRandomPosition(&row, &col);

        if (board[row][col]!= '-') {
            continue;
        }

        board[row][col] = 'X';

        playerTurns++;
        if (playerTurns == 2) {
            computerTurns++;
            playerTurns = 0;
        }

        if (computerTurns == 10) {
            printf("Computer wins!\n");
            break;
        }

        int flag = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == 'X') {
                    flag = 1;
                }
            }
        }

        if (flag) {
            printf("Player wins!\n");
            break;
        }
    }

    return 0;
}