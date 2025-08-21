//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(char board[][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[][3]) {
    for (int i = 0; i < 3; i++) {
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

int main() {
    srand(time(NULL));
    char board[3][3];
    initBoard(board);
    int player = 1;
    while (1) {
        system("clear");
        printBoard(board);
        int row, col;
        if (player % 2 == 1) {
            row = rand() % 3;
            col = rand() % 3;
            while (board[row][col]!= '-') {
                row = rand() % 3;
                col = rand() % 3;
            }
            board[row][col] = 'X';
        } else {
            printf("Player %d's turn.\n", player);
            scanf("%d %d", &row, &col);
            while (board[row][col]!= '-') {
                printf("Invalid move. Try again.\n");
                scanf("%d %d", &row, &col);
            }
            board[row][col] = 'O';
        }
        if (checkWin(board)) {
            printf("Player %d wins!\n", player);
            break;
        }
        player++;
    }
    return 0;
}