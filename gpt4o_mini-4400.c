//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define WHITE 'O'
#define BLACK 'X'
#define EMPTY ' '

void initializeBoard(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = WHITE; // Top rows for white
                } else if (i > 4) {
                    board[i][j] = BLACK; // Bottom rows for black
                } else {
                    board[i][j] = EMPTY; // All empty in the middle
                }
            } else {
                board[i][j] = EMPTY; // Even indexed positions are empty
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("  a b c d e f g h\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    if (endX < 0 || endY < 0 || endX >= SIZE || endY >= SIZE) return 0; // Out of bounds
    if (board[endX][endY] != EMPTY) return 0; // Destination not empty

    int direction = (board[startX][startY] == WHITE) ? 1 : -1; // Movement direction
    if (endX - startX == direction && abs(endY - startY) == 1) {
        return 1; // Simple move
    }
    if (endX - startX == 2 * direction && abs(endY - startY) == 2) {
        // Check if jumping over an opponent's piece
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (board[midX][midY] != EMPTY &&
            board[midX][midY] != board[startX][startY]) {
            return 1; // Valid jump
        }
    }
    return 0; // Invalid move
}

void makeMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY]; // Move piece
    board[startX][startY] = EMPTY; // Clear old position
    // Check for jump
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        board[midX][midY] = EMPTY; // Remove jumped piece
    }
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int playerTurn = 0;
    char playerPieces[] = {WHITE, BLACK};

    while (1) {
        printBoard(board);
        printf("Player %d's turn (%c): ", playerTurn + 1, playerPieces[playerTurn]);
        char startCol, endCol;
        int startRow, endRow;
        scanf(" %c%d %c%d", &startCol, &startRow, &endCol, &endRow);

        startCol -= 'a'; // Convert columns from a-h to 0-7
        startRow -= 1;   // Convert rows from 1-8 to 0-7
        endCol -= 'a';
        endRow -= 1;

        if (isValidMove(board, startRow, startCol, endRow, endCol)) {
            makeMove(board, startRow, startCol, endRow, endCol);
            playerTurn = 1 - playerTurn; // Switch turn
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}