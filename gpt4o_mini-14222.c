//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'
#define SIZE 8

void printBoard(char board[SIZE][SIZE]) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    board[i][j] = PLAYER1;  // Player 1's pieces
                } else if (i > 4) {
                    board[i][j] = PLAYER2;  // Player 2's pieces
                } else {
                    board[i][j] = EMPTY;     // Empty spaces
                }
            } else {
                board[i][j] = EMPTY;         // Dark squares remain empty
            }
        }
    }
}

int isValidMove(int startRow, int startCol, int endRow, int endCol, char player, char board[SIZE][SIZE]) {
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) return 0; // Out of bounds
    if (board[endRow][endCol] != EMPTY) return 0;  // Target square must be empty

    int direction = (player == PLAYER1) ? 1 : -1; // PLAYER1 moves down, PLAYER2 moves up

    if (endRow - startRow == direction) {
        if (abs(endCol - startCol) == 1) {
            return 1; // Simple move
        }
    } else if (endRow - startRow == 2 * direction) {
        int jumpedRow = startRow + direction;
        int jumpedCol = (startCol + endCol) / 2;
        if (board[jumpedRow][jumpedCol] != EMPTY && board[jumpedRow][jumpedCol] != player) {
            return 1; // Valid jump
        }
    }
    return 0; // Invalid move
}

void makeMove(int startRow, int startCol, int endRow, int endCol, char player, char board[SIZE][SIZE]) {
    board[endRow][endCol] = player;
    board[startRow][startCol] = EMPTY;

    if (abs(endRow - startRow) == 2) { // If it's a jump
        int jumpedRow = (startRow + endRow) / 2;
        int jumpedCol = (startCol + endCol) / 2;
        board[jumpedRow][jumpedCol] = EMPTY; // Remove jumped piece
    }
}

int checkVictory(char board[SIZE][SIZE]) {
    int player1Count = 0, player2Count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1Count++;
            if (board[i][j] == PLAYER2) player2Count++;
        }
    }

    if (player1Count == 0) return 2; // Player 2 wins
    if (player2Count == 0) return 1; // Player 1 wins

    return 0; // No winner yet
}

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = PLAYER1;
    int startRow, startCol, endRow, endCol, victoryStatus;

    initializeBoard(board);
    
    printf("Greetings, dear reader! Join me, Sherlock Holmes, in this game of strategy.\n\n");

    while (1) {
        printBoard(board);
        printf("Player %c, make your move (startRow startCol endRow endCol): ", currentPlayer);
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (isValidMove(startRow, startCol, endRow, endCol, currentPlayer, board)) {
            makeMove(startRow, startCol, endRow, endCol, currentPlayer, board);
            victoryStatus = checkVictory(board);
            if (victoryStatus != 0) {
                printBoard(board);
                printf("Player %c wins! The game is concluded, dear Watson.\n", (victoryStatus == 1) ? PLAYER1 : PLAYER2);
                break;
            }

            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch players
        } else {
            printf("Invalid move, please try again with the cunning of a detective.\n");
        }
    }

    return 0;
}