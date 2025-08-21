//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 4
#define COL 4

void initBoard(char board[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeCard(char board[ROW][COL], int row, int col, char card) {
    board[row][col] = card;
}

int checkMatch(char board[ROW][COL], int row, int col) {
    if (row >= 0 && row < ROW && col >= 0 && col < COL) {
        if (board[row][col]!= '-') {
            return 1;
        }
    }
    return 0;
}

int checkWin(char board[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (board[i][j] == '-') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    char board[ROW][COL];
    initBoard(board);
    int cardsPlaced = 0;
    while (cardsPlaced < ROW * COL) {
        int row = rand() % ROW;
        int col = rand() % COL;
        if (checkMatch(board, row, col)) {
            placeCard(board, row, col, 'X');
            cardsPlaced++;
        }
    }
    printBoard(board);
    int userRow, userCol;
    while (1) {
        printf("Enter row and column: ");
        scanf("%d %d", &userRow, &userCol);
        if (checkMatch(board, userRow, userCol)) {
            if (board[userRow][userCol] == 'X') {
                printf("Correct!\n");
            } else {
                printf("Incorrect.\n");
            }
        } else {
            printf("Invalid input.\n");
        }
        if (checkWin(board)) {
            printf("You win!\n");
            break;
        }
    }
    return 0;
}