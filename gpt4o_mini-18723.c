//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define BLACK 'B'
#define WHITE 'W'

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) { // Fill the black squares
                if (i < 3) {
                    board[i][j] = BLACK; // Black pieces
                } else if (i > 4) {
                    board[i][j] = WHITE; // White pieces
                } else {
                    board[i][j] = EMPTY; // Empty squares
                }
            } else {
                board[i][j] = EMPTY; // Empty squares
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int targetX, int targetY, char board[SIZE][SIZE], char player) {
    // Check if within bounds
    if (targetX < 0 || targetX >= SIZE || targetY < 0 || targetY >= SIZE) {
        return 0;
    }
    // Valid movement conditions
    if (board[startX][startY] == player && board[targetX][targetY] == EMPTY) {
        if ((player == WHITE && targetX == startX + 1) ||
            (player == BLACK && targetX == startX - 1)) {
            return 1; // Normal move
        }
        // Check for jumping
        int midX = (startX + targetX) / 2;
        int midY = (startY + targetY) / 2;
        if (board[midX][midY] != EMPTY && board[midX][midY] != player) {
            if ((player == WHITE && targetX == startX + 2) ||
                (player == BLACK && targetX == startX - 2)) {
                return 2; // Jump move
            }
        }
    }
    return 0; // Invalid move
}

void makeMove(int startX, int startY, int targetX, int targetY, char board[SIZE][SIZE]) {
    // Move the piece
    board[targetX][targetY] = board[startX][startY];
    board[startX][startY] = EMPTY;

    // Check for jump and remove opponent's piece
    if (abs(targetX - startX) == 2) {
        int midX = (startX + targetX) / 2;
        int midY = (startY + targetY) / 2;
        board[midX][midY] = EMPTY; // Remove opponent's piece
    }
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    char currentPlayer = WHITE; // Start with White
    int startX, startY, targetX, targetY;
    char colStart, colTarget;

    printf("Welcome to C Checkers! Ready to jump into action? Let's go!\n");

    while (1) {
        printBoard(board);
        printf("Current player: %c, Your turn! Choose your piece (row col, e.g., A3): ", currentPlayer);
        scanf(" %c%d", &colStart, &startX);
        startY = colStart - 'A';

        printf("Choose where to move it (row col, e.g., B4): ");
        scanf(" %c%d", &colTarget, &targetX);
        targetY = colTarget - 'A';

        startX -= 1; // Adjust for 0 index
        targetX -= 1; // Adjust for 0 index

        int moveType = isValidMove(startX, startY, targetX, targetY, board, currentPlayer);
        if (moveType > 0) {
            makeMove(startX, startY, targetX, targetY, board);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
        } else {
            printf("Oops! That move wasn't valid. Try again!\n");
        }

        // Add some logic to check for game over or win conditions
    }

    printf("Thanks for playing! Until next time!\n");
    return 0;
}