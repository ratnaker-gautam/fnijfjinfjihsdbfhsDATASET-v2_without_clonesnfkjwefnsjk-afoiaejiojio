//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[SIZE][SIZE];
int currentPlayer;

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = PLAYER1;
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = PLAYER2;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startRow, int startCol, int endRow, int endCol) {
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) return 0;
    if (board[endRow][endCol] != EMPTY) return 0;
    if ((endRow - startRow) * (endRow - startRow) == 1 && abs(endCol - startCol) == 1) {
        return 1;
    }
    if ((endRow - startRow) * (endRow - startRow) == 4 && abs(endCol - startCol) == 2) {
        int midRow = (endRow + startRow) / 2;
        int midCol = (endCol + startCol) / 2;
        if (board[midRow][midCol] != EMPTY && board[midRow][midCol] != (currentPlayer == 1 ? PLAYER1 : PLAYER2)) {
            return 1;
        }
    }
    return 0;
}

void makeMove(int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = EMPTY;
    if (abs(endRow - startRow) == 2) {
        int midRow = (endRow + startRow) / 2;
        int midCol = (endCol + startCol) / 2;
        board[midRow][midCol] = EMPTY;
    }
}

int isGameOver() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == (currentPlayer == 1 ? PLAYER1 : PLAYER2)) {
                return 0;
            }
        }
    }
    return 1;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}

int convertColumn(char col) {
    return col - 'a';
}

int convertRow(int row) {
    return SIZE - row - 1;
}

int main() {
    initializeBoard();
    currentPlayer = 1;

    while (1) {
        printBoard();
        printf("Player %d's turn (%c). Enter your move (ex: e3 f4): ", currentPlayer, currentPlayer == 1 ? PLAYER1 : PLAYER2);
        
        char start[3], end[3];
        scanf("%s %s", start, end);
        
        int startRow = convertRow(start[1] - '0');
        int startCol = convertColumn(start[0]);
        int endRow = convertRow(end[1] - '0');
        int endCol = convertColumn(end[0]);

        if (isValidMove(startRow, startCol, endRow, endCol)) {
            makeMove(startRow, startCol, endRow, endCol);
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }

        if (isGameOver()) {
            printBoard();
            printf("Player %d wins!\n", currentPlayer);
            break;
        }

        switchPlayer();
    }

    return 0;
}