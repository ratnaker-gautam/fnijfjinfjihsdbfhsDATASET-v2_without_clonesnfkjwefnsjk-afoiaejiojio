//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int board[ROWS][COLS];
int player = 1;
int choice;
int flag = 0;

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }
}

void displayBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == -1) {
                printf(" ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int checkWin() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == -1) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int i, j;
    srand(time(NULL));
    initBoard();
    while (flag == 0) {
        system("clear");
        displayBoard();
        printf("\nPlayer %d's turn.\n", player);
        choice = rand() % 8;
        while (choice == -1 || board[choice / 4][choice % 4]!= -1) {
            choice = rand() % 8;
        }
        board[choice / 4][choice % 4] = player;
        if (checkWin()) {
            flag = 1;
            printf("\nPlayer %d wins!\n", player);
        } else {
            player = (player == 1)? 2 : 1;
        }
    }
    return 0;
}