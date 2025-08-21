//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) board[i][j] = PLAYER1;
                else if (i > 4) board[i][j] = PLAYER2;
                else board[i][j] = EMPTY;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("   A B C D E F G H\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

int isValidMove(char board[SIZE][SIZE], int srcRow, int srcCol, int destRow, int destCol, char player) {
    if (destRow < 0 || destRow >= SIZE || destCol < 0 || destCol >= SIZE) return 0;
    if (board[destRow][destCol] != EMPTY) return 0;
    int direction = (player == PLAYER1) ? 1 : -1;
    
    if (destRow == srcRow + direction && abs(destCol - srcCol) == 1) {
        return 1;
    } else if (destRow == srcRow + 2 * direction && abs(destCol - srcCol) == 2) {
        int midRow = (srcRow + destRow) / 2;
        int midCol = (srcCol + destCol) / 2;
        return (board[midRow][midCol] != EMPTY && board[midRow][midCol] != player);
    }
    return 0;
}

void movePiece(char board[SIZE][SIZE], int srcRow, int srcCol, int destRow, int destCol) {
    char player = board[srcRow][srcCol];
    board[destRow][destCol] = player;
    board[srcRow][srcCol] = EMPTY;

    // Capture
    if (abs(destRow - srcRow) == 2) {
        int midRow = (srcRow + destRow) / 2;
        int midCol = (srcCol + destCol) / 2;
        board[midRow][midCol] = EMPTY;
    }
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) return 0;
        }
    }
    return 1;
}

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = PLAYER1;
    char input[10];
    int srcRow, srcCol, destRow, destCol;

    initBoard(board);

    while (1) {
        printBoard(board);
        printf("Player %c's turn. Enter move (e.g., A3 B4): ", currentPlayer);
        fgets(input, sizeof(input), stdin);
        
        srcCol = input[0] - 'A';
        srcRow = input[1] - '1';
        destCol = input[3] - 'A';
        destRow = input[4] - '1';

        if (isValidMove(board, srcRow, srcCol, destRow, destCol, currentPlayer)) {
            movePiece(board, srcRow, srcCol, destRow, destCol);
            if (checkWin(board, currentPlayer == PLAYER1 ? PLAYER2 : PLAYER1)) {
                printBoard(board);
                printf("Player %c wins!\n", currentPlayer);
                return 0;
            }
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    return 0;
}