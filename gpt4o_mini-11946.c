//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) { // Only fill dark squares
                if (i < 3) {
                    board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'R'; // Red pieces
                } else {
                    board[i][j] = '.'; // Empty square
                }
            } else {
                board[i][j] = ' '; // Light squares
            }
        }
    }
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int startX, int startY, int endX, int endY, char player) {
    int direction = (player == 'R') ? 1 : -1;
    if (board[endX][endY] == '.' && startX + direction == endX && (startY - 1 == endY || startY + 1 == endY)) {
        return true; // Regular move
    }
    if (board[endX][endY] == 'B' && player == 'R' && board[endX + direction][endY - 1] == '.') {
        return true; // Jump over black piece
    }
    if (board[endX][endY] == 'B' && player == 'R' && board[endX + direction][endY + 1] == '.') {
        return true; // Jump over black piece
    }
    return false; // Invalid
}

bool movePiece(int startX, int startY, int endX, int endY) {
    char player = board[startX][startY];
    if (isValidMove(startX, startY, endX, endY, player)) {
        board[endX][endY] = player; // Move the piece
        board[startX][startY] = '.'; // Empty the starting square
        return true;
    }
    return false;
}

int main() {
    int startX, startY, endX, endY;
    char currentPlayer = 'R'; // Start with Red
    
    initializeBoard();
    printf("Welcome to Happy Checkers! Let's have some fun!\n");

    while (true) {
        printBoard();
        printf("Player %c, enter your move (e.g., 'a3 b4'): ", currentPlayer);
        char start[3], end[3];
        scanf("%s %s", start, end);

        startX = start[1] - '1';
        startY = start[0] - 'a';
        endX = end[1] - '1';
        endY = end[0] - 'a';

        if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE || 
            endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        if (movePiece(startX, startY, endX, endY)) {
            currentPlayer = (currentPlayer == 'R') ? 'B' : 'R'; // Switch player
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }

    return 0;
}