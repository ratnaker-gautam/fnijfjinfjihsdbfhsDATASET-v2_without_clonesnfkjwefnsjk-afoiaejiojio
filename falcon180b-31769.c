//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

int board[SIZE][SIZE] = {{0,0,0},{0,0,0},{0,0,0}};

void drawBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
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

int checkDraw() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void makeMove(int row, int col) {
    int x, y;
    if (row == 0) {
        x = 2;
        y = col;
    } else if (row == 1) {
        x = 1;
        y = col;
    } else {
        x = 0;
        y = col;
    }
    board[x][y] = 1;
}

int main() {
    int player = 1;
    int choice;
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    while (1) {
        system("clear");
        drawBoard();
        printf("\nPlayer %d's turn\n", player);
        choice = rand() % SIZE;
        i = choice / SIZE;
        j = choice % SIZE;
        if (board[i][j] == 0) {
            makeMove(i, j);
            if (checkWin()) {
                printf("Player %d wins!\n", player);
                break;
            } else if (checkDraw()) {
                printf("It's a draw.\n");
                break;
            }
            player++;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    return 0;
}