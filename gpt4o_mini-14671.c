//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row + col) % 2 == 0) {
                board[row][col] = ' ';
            } else {
                if (row < 3) {
                    board[row][col] = 'b'; // black piece
                } else if (row > 4) {
                    board[row][col] = 'r'; // red piece
                } else {
                    board[row][col] = ' ';
                }
            }
        }
    }
}

void printBoard() {
    printf("  A B C D E F G H\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
}

bool isValidMove(int startRow, int startCol, int endRow, int endCol, char player) {
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return false;
    }
    
    char opponentPiece = (player == 'r') ? 'b' : 'r';
    
    if (board[startRow][startCol] != player) {
        return false;
    }
    
    if (board[endRow][endCol] != ' ') {
        return false;
    }

    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;

    if (abs(rowDiff) == 1 && abs(colDiff) == 1) {
        return true;
    }

    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int middleRow = startRow + rowDiff / 2;
        int middleCol = startCol + colDiff / 2;
        return board[middleRow][middleCol] == opponentPiece;
    }

    return false;
}

void makeMove(int startRow, int startCol, int endRow, int endCol, char player) {
    board[endRow][endCol] = player; // move piece
    board[startRow][startCol] = ' '; // empty the original position

    if (abs(endRow - startRow) == 2) {
        int middleRow = (startRow + endRow) / 2;
        int middleCol = (startCol + endCol) / 2;
        board[middleRow][middleCol] = ' '; // remove opponent piece
    }
}

bool isGameOver() {
    int redCount = 0;
    int blackCount = 0;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == 'r') {
                redCount++;
            } else if (board[row][col] == 'b') {
                blackCount++;
            }
        }
    }
    return (redCount == 0 || blackCount == 0);
}

int main() {
    char player = 'r';
    initializeBoard();

    while (!isGameOver()) {
        printBoard();
        printf("Player %c's turn. Enter your move (e.g., A3 B4): ", player);

        char start[3], end[3];
        scanf("%s %s", start, end);

        int startRow = start[1] - '1';
        int startCol = start[0] - 'A';
        int endRow = end[1] - '1';
        int endCol = end[0] - 'A';

        if (isValidMove(startRow, startCol, endRow, endCol, player)) {
            makeMove(startRow, startCol, endRow, endCol, player);
            player = (player == 'r') ? 'b' : 'r'; // Switch players
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Game over!\n");
    printBoard();

    return 0;
}