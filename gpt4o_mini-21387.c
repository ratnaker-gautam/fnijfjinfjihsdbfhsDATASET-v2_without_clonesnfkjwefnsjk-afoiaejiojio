//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'B'; // Black pieces
            } else if (i > 4) {
                board[i][j] = 'R'; // Red pieces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard() {
    printf("  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isValidMove(int srcX, int srcY, int destX, int destY, char player) {
    if (destX < 0 || destX >= SIZE || destY < 0 || destY >= SIZE) return 0; // Out of bounds
    if (board[destX][destY] != ' ') return 0; // Destination must be empty

    int direction = (player == 'R') ? -1 : 1; // Red moves up, Black moves down
    if (destX == srcX + direction && abs(destY - srcY) == 1) {
        return 1; // Simple move
    }

    // Check captures
    if (destX == srcX + 2 * direction && abs(destY - srcY) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        if (board[midX][midY] != ' ' && board[midX][midY] != player) {
            return 1; // Valid capture
        }
    }

    return 0; // Invalid move
}

void makeMove(int srcX, int srcY, int destX, int destY) {
    char player = board[srcX][srcY];
    board[destX][destY] = player; // Move piece
    board[srcX][srcY] = ' '; // Clear old position

    // Capture check
    if (abs(destX - srcX) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        board[midX][midY] = ' '; // Remove captured piece
    }
}

int main() {
    int srcX, srcY, destX, destY;
    char player = 'R';
    initializeBoard();

    while (1) {
        printBoard();
        printf("Player %c's turn. Enter move (e.g., A1 B2): ", player);

        char srcCol, destCol;
        int srcRow, destRow;
        scanf(" %c%d %c%d", &srcCol, &srcRow, &destCol, &destRow);
        
        srcX = srcRow - 1;
        srcY = srcCol - 'A';
        destX = destRow - 1;
        destY = destCol - 'A';

        if (board[srcX][srcY] != player) {
            printf("Invalid source position. Try again.\n");
            continue;
        }

        if (isValidMove(srcX, srcY, destX, destY, player)) {
            makeMove(srcX, srcY, destX, destY);
            player = (player == 'R') ? 'B' : 'R'; // Switch players
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}